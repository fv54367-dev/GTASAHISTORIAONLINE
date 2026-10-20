#pragma once

#include <cstdint>
#include <CVector.h>

namespace Packets::Scripts
{
class CameraMirror;
}

// Mirrors the host's script camera (fixed camera / flyby / new scriptable cameras) on the clients while a synced
// mission scene runs, so everybody sees the same shot (position, direction and FOV).
class CCameraMirror
{
public:
    // called from `gameProcessEvent` every frame
    static void Process();
    static void HandlePacket(Packets::Scripts::CameraMirror* pPacket);

private:
    static bool IsScriptCameraActive();
    static void SendHost();
    static void UpdateClientWide();
    static void UpdateClient();
    static void ApplyCamera();
    static void RestoreCamera();
    static void ForgetCamera();

    // host
    static inline bool ms_bSentActive = false;
    static inline bool ms_bSentWide = false;
    static inline uint32_t ms_nLastWideSendTick = 0;
    static inline uint32_t ms_nLastSendTick = 0;

    // client: last snapshot received from the host
    static inline bool ms_bActive = false;
    static inline bool ms_bHasSnapshot = false;
    static inline uint32_t ms_nLastPacketTick = 0;
    static inline CVector ms_vecTargetSource{};
    static inline CVector ms_vecTargetFront{};
    static inline CVector ms_vecTargetUp{};
    static inline float ms_fTargetFov = 70.0f;

    // client: the authority's widescreen bars (kept in sync even when the camera itself is not mirrored)
    static inline bool ms_bHostWide = false;
    static inline bool ms_bWideForced = false;
    static inline uint32_t ms_nLastWideTick = 0;

    // client: camera actually applied, smoothed towards the last snapshot
    static inline bool ms_bCameraTaken = false;
    static inline bool ms_bHasSmoothed = false;
    static inline uint32_t ms_nLastFrameTick = 0;
    static inline CVector ms_vecSource{};
    static inline CVector ms_vecFront{};
    static inline CVector ms_vecUp{};
    static inline float ms_fFov = 70.0f;
    static inline float ms_fLastAppliedFov = -1.0f;
};
