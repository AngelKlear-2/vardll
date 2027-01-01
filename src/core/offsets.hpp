#pragma once
#include <cstdint>
#include <string>
#include <fstream>

// minimal json without external dep for offsets
struct Offsets {
    uintptr_t dwClientState           = 0;
    uintptr_t dwLocalPlayer           = 0;
    uintptr_t dwEntityList            = 0;
    uintptr_t dwGlowObjectManager     = 0;
    uintptr_t dwViewMatrix            = 0;
    uintptr_t dwClientState_ViewAngles= 0;

    uintptr_t m_iHealth               = 0x100;
    uintptr_t m_iTeamNum              = 0xF4;
    uintptr_t m_vecOrigin             = 0x138;
    uintptr_t m_vecViewOffset         = 0x108;
    uintptr_t m_dwBoneMatrix          = 0x26A8;
    uintptr_t m_bDormant              = 0xED;
    uintptr_t m_iGlowIndex            = 0xA438;
    uintptr_t m_flFlashDuration       = 0x10470;
    uintptr_t m_aimPunchAngle         = 0x303C;
    uintptr_t m_fFlags                = 0x104;
    uintptr_t m_bSpotted              = 0x93D;
    uintptr_t m_iCrosshairId          = 0x11838;
    uintptr_t m_hActiveWeapon         = 0x2F08;
    uintptr_t m_iItemDefinitionIndex  = 0x2FAA;
    uintptr_t m_iAccount              = 0x117B8;
    uintptr_t m_ArmorValue            = 0x117CC;
    uintptr_t m_vecVelocity           = 0x114;

    bool Load(const std::string& path);
    bool Save(const std::string& path) const;
};

inline Offsets g_off;
