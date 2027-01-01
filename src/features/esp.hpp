#pragma once
#include "../core/memory.hpp"
#include "../core/offsets.hpp"
#include "../core/shared_config.hpp"
#include <cmath>
#include <vector>

struct Vector {
    float x=0, y=0, z=0;
    Vector() = default;
    Vector(float X, float Y, float Z) : x(X), y(Y), z(Z) {}
    Vector operator-(const Vector& o) const { return {x-o.x, y-o.y, z-o.z}; }
    float Length() const { return sqrtf(x*x + y*y + z*z); }
    float Length2D() const { return sqrtf(x*x + y*y); }
};

struct QAngle {
    float pitch=0, yaw=0, roll=0;
};

struct Matrix3x4 {
    float m[3][4];
};

struct GlowObjectDefinition {
    void* entity;
    float r, g, b, a;
    uint8_t pad[16];
    bool renderWhenOccluded;
    bool renderWhenUnoccluded;
    bool fullBloom;
    uint8_t pad2[5];
    int glowStyle;
};

namespace features {

inline Vector GetBonePos(uintptr_t ent, int bone) {
    uintptr_t bm = mem::Read<uintptr_t>(ent + g_off.m_dwBoneMatrix);
    if (!bm) return {};
    Matrix3x4 mat = mem::Read<Matrix3x4>(bm + 0x30 * bone);
    return {mat.m[0][3], mat.m[1][3], mat.m[2][3]};
}

inline void DoGlow(uintptr_t clientBase) {
    if (!g_cfg || !g_cfg->espEnabled) return;

    uintptr_t local = mem::Read<uintptr_t>(clientBase + g_off.dwLocalPlayer);
    if (!local) return;
    int localTeam = mem::Read<int>(local + g_off.m_iTeamNum);

    uintptr_t glowMgr = mem::Read<uintptr_t>(clientBase + g_off.dwGlowObjectManager);
    if (!glowMgr) return;

    for (int i = 1; i <= 64; ++i) {
        uintptr_t ent = mem::Read<uintptr_t>(clientBase + g_off.dwEntityList + i * 0x10);
        if (!ent || ent == local) continue;
        if (mem::Read<bool>(ent + g_off.m_bDormant)) continue;
        int hp = mem::Read<int>(ent + g_off.m_iHealth);
        if (hp <= 0) continue;
        int team = mem::Read<int>(ent + g_off.m_iTeamNum);
        if (team == localTeam) continue;

        // radar
        if (g_cfg->radarHack)
            mem::Write(ent + g_off.m_bSpotted, true);

        int glowIdx = mem::Read<int>(ent + g_off.m_iGlowIndex);
        auto* glow = reinterpret_cast<GlowObjectDefinition*>(glowMgr + glowIdx * 0x38);
        if (!glow) continue;

        bool spotted = mem::Read<bool>(ent + g_off.m_bSpotted);
        const float* col = spotted ? g_cfg->visibleColor : g_cfg->espColor;

        glow->r = col[0];
        glow->g = col[1];
        glow->b = col[2];
        glow->a = col[3];
        glow->renderWhenOccluded = true;
        glow->renderWhenUnoccluded = false;
        glow->fullBloom = false;
    }
}

inline void DoAntiFlash(uintptr_t clientBase) {
    if (!g_cfg || !g_cfg->antiFlash) return;
    uintptr_t local = mem::Read<uintptr_t>(clientBase + g_off.dwLocalPlayer);
    if (!local) return;
    float flash = mem::Read<float>(local + g_off.m_flFlashDuration);
    if (flash > 0.f)
        mem::Write(local + g_off.m_flFlashDuration, 0.f);
}

} // namespace features
