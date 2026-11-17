// ---- the rest of the shot. The camera runs on the cutscene's spline (TheCamera.m_aPathArray, read the way
// CCam::Process_FlyBy 0x5B25F0 does) and the people walk their animations' root tracks, so both are known up to the
// next cut: the spot must suit the whole shot, not only its first frame (cameras pan, people walk about).
constexpr uintptr_t kPathFov = 0xB6F988, kPathRoll = 0xB6F98C, kPathPos = 0xB6F990, kPathTarget = 0xB6F994;
constexpr uintptr_t kClumpOffset = 0xB5F878;  // RpAnimBlend plugin offset: the CAnimBlendClumpData of a clump
constexpr uint16_t kModeFlyBy = 17;
constexpr float kCutKeys = 32.0f;  // keys closer than this (ms) are a cut: the camera jumps over them (0x8D0F80)

struct Spline {  // n keys of `stride` floats from d[1]: time (s), value(s), in tangent(s), out tangent(s)
    const float* d = nullptr;
    int n = 0, dims = 0, stride = 0;
    bool Load(uintptr_t at, int dimensions) {
        d = scene_game::Ref<const float*>(at);
        dims = dimensions;
        stride = 1 + dims * 3;
        n = d ? (int)d[0] : 0;
        return n >= 2 && n < 4000;
    }
    const float* Key(int k) const { return d + 1 + k * stride; }
    float Time(int k) const { return (Key(k)[0] - d[1]) * 1000.0f; }  // ms on the camera's clock
    // a cubic Bezier from a key's value over its out tangent and the next key's in tangent, a straight line where
    // the out tangents lie on the values (0x5B2090)
    void At(float t, float* out) const {
        int k = 0;
        while (k < n - 2 && Time(k + 1) <= t) ++k;
        if (k < n - 2 && Time(k + 1) - Time(k) <= kCutKeys) ++k;  // a cut: the camera is on the next key at once
        const float *a = Key(k), *b = Key(k + 1);
        float span = Time(k + 1) - Time(k);
        float u = span > 0 ? std::clamp((t - Time(k)) / span, 0.0f, 1.0f) : 1.0f, v = 1 - u;
        bool line = true;  // the key's out tangents on its values in every dimension (0x5B2090, 1D 0x5B2330)
        for (int i = 0; i < dims; ++i) line = line && a[1 + 2 * dims + i] == a[1 + i];
        for (int i = 0; i < dims; ++i) {
            float p0 = a[1 + i], c0 = a[1 + 2 * dims + i], c1 = b[1 + dims + i], p1 = b[1 + i];
            out[i] = line ? p0 + (p1 - p0) * u : v * v * v * p0 + 3 * v * v * u * c0 + 3 * v * u * u * c1 + u * u * u * p1;
        }
    }
    // the next cut after t: two keys at (almost) the same time far apart; the shot ends at `from`, the next starts at `to`
    bool NextCut(float t, float jump, float& from, float& to) const {
        for (int k = 1; k < n; ++k) {
            if (Time(k) <= t || Time(k) - Time(k - 1) > kCutKeys) continue;
            float d2 = 0;
            for (int i = 1; i <= dims; ++i) d2 += (Key(k)[i] - Key(k - 1)[i]) * (Key(k)[i] - Key(k - 1)[i]);
            if (d2 > jump * jump) {
                from = Time(k - 1), to = Time(k);
                return true;
            }
        }
        return false;
    }
};

struct View {  // the camera at one moment of the shot and how it projects: screen = centre + (x/z, y/z) * k
    scene_game::CVector pos, fwd, right, up;
    float kx = 0, ky = 0, cx = 0, cy = 0;
};

bool ToScreen(const View& v, const scene_game::CVector& p, float& sx, float& sy, float& depth) {
    scene_game::CVector d = p - v.pos;
    depth = d.Dot(v.fwd);
    if (depth < 0.3f) return false;
    sx = v.cx + d.Dot(v.right) / depth * v.kx;
    sy = v.cy - d.Dot(v.up) / depth * v.ky;
    return true;
}

struct CameraPath {
    Spline fov, roll, pos, target;
    bool Load() { return fov.Load(kPathFov, 1) && roll.Load(kPathRoll, 1) && pos.Load(kPathPos, 3) && target.Load(kPathTarget, 3); }
    void At(float t, View& v, float& f) const {
        float p[3], q[3], r = 0;
        pos.At(t, p);
        target.At(t, q);
        fov.At(t, &f);
        roll.At(t, &r);
        // the keys are relative to the camera's copy of the cutscene's offset: the cutscene's own one is lifted by
        // 1 m once the scene is set up (CCutsceneMgr::SetupCutsceneToStart)
        scene_game::CVector o = scene_game::Ref<scene_game::CVector>(addr::TheCamera + 0x884);  // CCamera::m_vecCutSceneOffset
        v.pos = o + scene_game::CVector{p[0], p[1], p[2]};
        v.fwd = (scene_game::CVector{q[0], q[1], q[2]} - scene_game::CVector{p[0], p[1], p[2]}).Normalized();
        float a = r * 0.0174533f + 1.5707963f;  // the roll tilts the up vector
        scene_game::CVector left = scene_game::CVector{std::cos(a), 0, std::sin(a)}.Cross(v.fwd).Normalized();
        v.up = v.fwd.Cross(left);
        v.right = left * -1.0f;
    }
};

// how the frame being drawn projects, with the game's own numbers (they scale with the field of view)
bool Calibrate(View& v) {
    float x0, y0, d0, x1, y1, d1, x2, y2, d2;
    scene_game::CVector c = v.pos + v.fwd * 10.0f;
    if (!WorldToScreen(c, x0, y0, d0) || !WorldToScreen(c + v.right, x1, y1, d1) || !WorldToScreen(c + v.up, x2, y2, d2))
        return false;
    v.cx = x0, v.cy = y0, v.kx = (x1 - x0) * 10.0f, v.ky = (y0 - y2) * 10.0f;
    return std::fabs(v.kx) > 1.0f && std::fabs(v.ky) > 1.0f;
}

View g_now;  // the frame being analysed
bool g_nowOk = false;
bool ToScreenNow(const scene_game::CVector& p, float& sx, float& sy, float& depth) {
    return g_nowOk ? ToScreen(g_now, p, sx, sy, depth) : WorldToScreen(p, sx, sy, depth);
}

// A person of the cutscene moves by its animation's root track (CCutsceneObject::ProcessControl adds the root's
// motion to its position), so the track tells where it will be.
struct Track {
    const uint8_t* seq = nullptr;  // CAnimBlendSequence of the root
    float time = 0;                // the animation's current time (s)
};
bool TrackOf(scene_game::CEntity* e, Track& tr) {
    auto* clump = e ? (uint8_t*)e->RwObject() : nullptr;
    if (!clump || clump[0] != 2) return false;
    auto* data = scene_game::Ref<uint8_t*>((uintptr_t)clump + scene_game::Ref<uint32_t>(kClumpOffset));  // CAnimBlendClumpData
    auto* link = data ? scene_game::Field<uint8_t*>(data, 0x00) : nullptr;                    // the first association's link (+4)
    auto* hier = link ? scene_game::Field<uint8_t*>(link - 4, 0x14) : nullptr;                 // CAnimBlendAssociation::m_BlendHier
    auto* seqs = hier ? scene_game::Field<uint8_t*>(hier, 0x04) : nullptr;
    if (!seqs || !scene_game::Field<uint16_t>(hier, 0x08) || !(scene_game::Field<uint16_t>(seqs, 0x04) & 2)) return false;  // the root moves
    tr.seq = seqs;
    tr.time = scene_game::Field<float>(link - 4, 0x20);  // m_CurrentTime
    return true;
}
scene_game::CVector RootAt(const uint8_t* seq, float t) {  // the root's translation at t (s); key frames hold time steps
    int frames = scene_game::Field<uint16_t>(seq, 0x06);
    auto* f = scene_game::Field<const uint8_t*>(seq, 0x08);
    bool packed = (scene_game::Field<uint16_t>(seq, 0x04) & 4) != 0;
    scene_game::CVector prev{};
    float at = 0, prevAt = 0;
    for (int i = 0; f && i < frames; ++i) {
        scene_game::CVector p;
        if (packed) {  // KeyFrameTransCompressed: rotation, step (1/60 s), translation (1/1024 m)
            auto* k = (const int16_t*)(f + i * 16);
            at += k[4] / 60.0f;
            p = {k[5] / 1024.0f, k[6] / 1024.0f, k[7] / 1024.0f};
        } else {  // KeyFrameTrans
            auto* k = (const float*)(f + i * 32);
            at += k[4];
            p = {k[5], k[6], k[7]};
        }
        if (at >= t) return i == 0 || at <= prevAt ? p : prev + (p - prev) * ((t - prevAt) / (at - prevAt));
        prev = p;
        prevAt = at;
    }
    return prev;
}
scene_game::CVector FeetLater(const Track& tr, const scene_game::CVector& feet, float dt) {
    if (!tr.seq) return feet;
    scene_game::CVector d = RootAt(tr.seq, tr.time + dt) - RootAt(tr.seq, tr.time);
    return feet + scene_game::CVector{d.x, d.y, 0};
}
// The way a person of the cutscene faces at t (s). CCutsceneObject::ProcessControl only moves its matrix, which faces north
// from first to last, and the root of the animation turns the body. By that matrix "at CJ's side" was 1.5 m along the map's x
// wherever he looked: 37 s in his face in a talk of INTRO1A, 64 of 343 s in front of him in five scenes (05.11). The root's
// rotation takes x to where he faces: over 883 stretches of all the cutscenes it goes the way he walks (0.9 on average).
scene_game::CVector FacingAt(const uint8_t* seq, float t) {
    int frames = scene_game::Field<uint16_t>(seq, 0x06);
    auto* f = scene_game::Field<const uint8_t*>(seq, 0x08);
    bool packed = (scene_game::Field<uint16_t>(seq, 0x04) & 4) != 0;
    float x = 0, y = 0, z = 0, w = 1, at = 0;
    for (int i = 0; f && i < frames; ++i) {
        if (packed) {  // KeyFrameTransCompressed: rotation (1/4096), step (1/60 s)
            auto* k = (const int16_t*)(f + i * 16);
            x = k[0] / 4096.0f, y = k[1] / 4096.0f, z = k[2] / 4096.0f, w = k[3] / 4096.0f;
            at += k[4] / 60.0f;
        } else {  // KeyFrameTrans
            auto* k = (const float*)(f + i * 32);
            x = k[0], y = k[1], z = k[2], w = k[3];
            at += k[4];
        }
        if (at >= t) break;
    }
    return Flat({1.0f - 2.0f * (y * y + z * z), 2.0f * (x * y + w * z), 0.0f});
}
scene_game::CVector CjFacing() {
    Track tr;
    return TrackOf(CutsceneCj(), tr) ? FacingAt(tr.seq, tr.time) : scene_game::CVector{0, 1, 0};
}
// In front of CJ: within 50 degrees of his facing, this near. He talks that way, and nobody stands there.
constexpr float kFrontCos = 0.64f, kFrontNear = 4.0f;
bool InFrontOf(const scene_game::CVector& who, const scene_game::CVector& facing, const scene_game::CVector& feet) {
    scene_game::CVector d = feet - who;
    float len = d.Length2D();
    return len < kFrontNear && d.x * facing.x + d.y * facing.y > kFrontCos * len;
}

struct Sample {  // a moment later in the shot
    float dt;    // seconds after the frame analysed
    View view;
    scene_game::CVector cj;
    scene_game::CVector cjFwd{};              // the way he faces (the plan's moments only)
    std::vector<scene_game::CVector> actors;  // as Scene::actors
    std::vector<scene_game::CVector> cars;    // as Scene::cars
};
std::vector<Sample> g_ahead;
float g_shotFrom = 0, g_shotTo = 0;  // the camera's clock (ms) at the next cut: this shot ends, the next one starts

// The host's game decides and the partner's follows: each spot goes with the moment (the camera's clock) its
// shot begins, and the partner's copy of the cutscene takes it on when it gets there (it runs a little behind).
struct Decision {
    Spot spot;
    float at;
};
std::deque<Decision> g_follow;  // partner: the host's choices still to come
bool g_decided = false;         // host: a choice not sent yet
float g_decidedAt = 0;
struct {
    scene_game::CVector cj;
    float at;
    bool armed;
} g_check{};  // where CJ's track says CJ will be (review logs)

struct Car {  // a vehicle of the cutscene (a prop: no collision, it may drive through the partner)
    int index = -1;  // its cutscene object
    scene_game::CVector pos;
    Bounds b;  // its footprint around pos
    Track track;
    bool Covers(const scene_game::CVector& p, const scene_game::CVector& at, float margin) const {  // p on it when the car is at `at`
        scene_game::CVector d = p - at;
        return d.x > b.x0 - margin && d.x < b.x1 + margin && d.y > b.y0 - margin && d.y < b.y1 + margin;
    }
};

struct Scene {
    scene_game::CVector cam, cj;
    scene_game::CEntity* who = nullptr;  // at cj: CJ, or the person of the scene a shot without CJ is about (Elsewhere)
    scene_game::CVector camFwd;
    float fov = 70;
    float floor = 0;  // under CJ
    Body cjBody{};
    bool cjOnScreen = false;
    bool cjInCar = false;  // CJ within a car's footprint (InCar tells whether he sits in it)
    std::vector<Actor> actors;
    std::vector<Car> cars;
    float w = 0, h = 0;
};

