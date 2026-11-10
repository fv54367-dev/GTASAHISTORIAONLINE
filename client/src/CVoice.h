#pragma once
#include "network/packets/voice.h"
class CVoice
{
public:
    inline static bool ms_bMuted = false;
    static void Process();
    static void Shutdown();
    static void Configure(const Packets::Voice::Settings& settings);
    static void Receive(const Packets::Voice::Frame& frame);
    static bool ShouldDraw();
    static void Draw();
};
