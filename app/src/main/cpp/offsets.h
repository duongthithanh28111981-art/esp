#pragma once
#include <cstdint>

namespace ff {
    constexpr uintptr_t MatchGame_m_Match   = 0x90;
    constexpr uintptr_t Match_LocalPlayer   = 0xD8;

    constexpr uintptr_t Player_IsDead       = 0x60;
    constexpr uintptr_t Player_MainCamera   = 0x460;
    constexpr uintptr_t Player_Pos1         = 0x2E8;
    constexpr uintptr_t Player_Pos2         = 0x398;
    constexpr uintptr_t Player_Pos3         = 0x3BC;
    constexpr uintptr_t Player_TeamModeId   = 0x4AC;
    constexpr uintptr_t HudCurrentHp        = 0x140;
    constexpr uintptr_t HudTotalHp          = 0x154;
    constexpr uintptr_t EntityDataStore     = 0x90;
    constexpr uintptr_t DataStoreDict       = 0x90;
    constexpr uintptr_t TransformPosition   = 0x38;

    constexpr uintptr_t CamPitch            = 0xC0;
    constexpr uintptr_t CamYaw              = 0xC4;
    constexpr uintptr_t AimRotationQuat     = 0x1C9C;
    constexpr uintptr_t Camera_Matrix       = 0x2E4;

    constexpr uintptr_t Dict_Entries        = 0x18;
    constexpr uintptr_t Dict_Count          = 0x20;
    constexpr uintptr_t DictEntry_Size      = 0x20;
    constexpr uintptr_t DictEntry_Value     = 0x18;
}
