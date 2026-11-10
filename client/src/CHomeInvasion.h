#pragma once
#include <cstdint>
class CRunningScript;
class CPedClothesDesc;
namespace Packets::Scripts { class HomeInvasion; }
class CHomeInvasion
{
public:
    static void Process();
    static void OnCommandStart(CRunningScript* script, uint16_t opcode);
    static void OnCommandExecuted(CRunningScript* script, uint16_t opcode);
    static void Receive(const Packets::Scripts::HomeInvasion& packet);
    static bool OwnsNoise();
    static void StripMissionLook(CPedClothesDesc& clothes);
};
