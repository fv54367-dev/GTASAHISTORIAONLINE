#pragma once
namespace Packets::Scripts { class CutscenePartners; }
class CCutscenePartners {
public:
    static void Init();
    static void Process();
    static void Render();
    static void Reset();
    static void HandlePacket(const Packets::Scripts::CutscenePartners& packet);
};
