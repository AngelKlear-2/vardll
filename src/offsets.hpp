#pragma once
#include <cstdint>

// Legacy CSGO (csgo_linux64) offsets — update if your build differs
namespace Offsets {
    constexpr uintptr_t dwClientState            = 0x59F19C;
    constexpr uintptr_t dwLocalPlayer            = 0xDEA964;
    constexpr uintptr_t dwEntityList             = 0x4DFFF7C;
    constexpr uintptr_t dwGlowObjectManager      = 0x535A9D8;
    constexpr uintptr_t dwForceJump              = 0x52BBC7C;
    constexpr uintptr_t dwViewMatrix             = 0x4DF0D84;
    constexpr uintptr_t dwClientState_ViewAngles = 0x4D90;
    constexpr uintptr_t dwClientState_GetLocalPlayer = 0x180;

    constexpr uintptr_t m_iHealth                = 0x100;
    constexpr uintptr_t m_iTeamNum               = 0xF4;
    constexpr uintptr_t m_vecOrigin              = 0x138;
    constexpr uintptr_t m_vecViewOffset          = 0x108;
    constexpr uintptr_t m_dwBoneMatrix           = 0x26A8;
    constexpr uintptr_t m_bDormant               = 0xED;
    constexpr uintptr_t m_iGlowIndex             = 0xA438;
    constexpr uintptr_t m_flFlashDuration        = 0x10470;
    constexpr uintptr_t m_aimPunchAngle          = 0x303C;
    constexpr uintptr_t m_vecVelocity            = 0x114;
}
