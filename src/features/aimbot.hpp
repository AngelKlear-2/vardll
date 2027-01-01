#pragma once
#include "esp.hpp"
#include "../menu/keybind.hpp"
#include <algorithm>
#include <cmath>
#include <random>

namespace features {

inline float GetFov(const QAngle& view, const QAngle& aim) {
    float dp = aim.pitch - view.pitch;
    float dy = aim.yaw - view.yaw;
    if (dy > 180.f) dy -= 360.f;
    if (dy < -180.f) dy += 360.f;
    return sqrtf(dp*dp + dy*dy);
}

inline QAngle CalcAngle(const Vector& src, const Vector& dst) {
    Vector d = dst - src;
    float hyp = sqrtf(d.x*d.x + d.y*d.y);
    QAngle a;
    a.pitch = -atan2f(d.z, hyp) * (180.f / 3.14159265f);
    a.yaw   =  atan2f(d.y, d.x) * (180.f / 3.14159265f);
    a.roll  = 0.f;
    return a;
}

inline QAngle SmoothAngle(const QAngle& current, const QAngle& target, float smooth) {
    if (smooth <= 1.f) return target;
    QAngle delta;
    delta.pitch = target.pitch - current.pitch;
    delta.yaw   = target.yaw - current.yaw;
    if (delta.yaw > 180.f) delta.yaw -= 360.f;
    if (delta.yaw < -180.f) delta.yaw += 360.f;

    static std::mt19937 rng{std::random_device{}()};
    std::uniform_real_distribution<float> noise(-0.04f, 0.04f);

    QAngle out;
    out.pitch = current.pitch + delta.pitch / smooth + noise(rng);
    out.yaw   = current.yaw   + delta.yaw   / smooth + noise(rng);
    out.roll  = 0.f;
    return out;
}

inline void DoSilentAim(uintptr_t clientBase, uintptr_t engineBase) {
    if (!g_cfg || !g_cfg->silentAim) return;

    // aim key check
    if (g_cfg->keyAim.load() != 0 && !keybind::Down(g_cfg->keyAim.load()))
        return;

    uintptr_t local = mem::Read<uintptr_t>(clientBase + g_off.dwLocalPlayer);
    if (!local) return;

    uintptr_t clientState = mem::Read<uintptr_t>(engineBase + g_off.dwClientState);
    if (!clientState) return;

    QAngle view = mem::Read<QAngle>(clientState + g_off.dwClientState_ViewAngles);
    Vector eye  = mem::Read<Vector>(local + g_off.m_vecOrigin) +
                  mem::Read<Vector>(local + g_off.m_vecViewOffset);

    if (g_cfg->rcs) {
        QAngle punch = mem::Read<QAngle>(local + g_off.m_aimPunchAngle);
        view.pitch -= punch.pitch * 2.f;
        view.yaw   -= punch.yaw   * 2.f;
    }

    float bestScore = 9999.f;
    QAngle bestAng{};
    bool found = false;
    int localTeam = mem::Read<int>(local + g_off.m_iTeamNum);
    Vector localOrigin = mem::Read<Vector>(local + g_off.m_vecOrigin);

    for (int i = 1; i <= 64; ++i) {
        uintptr_t ent = mem::Read<uintptr_t>(clientBase + g_off.dwEntityList + i * 0x10);
        if (!ent || ent == local) continue;
        if (mem::Read<bool>(ent + g_off.m_bDormant)) continue;
        int hp = mem::Read<int>(ent + g_off.m_iHealth);
        if (hp <= 0) continue;
        int team = mem::Read<int>(ent + g_off.m_iTeamNum);
        if (team == localTeam) continue;

        if (g_cfg->aimVisibleOnly && !mem::Read<bool>(ent + g_off.m_bSpotted))
            continue;

        Vector head = GetBonePos(ent, g_cfg->aimBone.load());
        if (head.Length() < 1.f) continue;

        QAngle ang = CalcAngle(eye, head);
        float fov = GetFov(view, ang);
        if (fov > g_cfg->aimFov.load()) continue;

        float score = 0.f;
        int mode = g_cfg->targetMode.load();
        if (mode == 0) score = fov;
        else if (mode == 1) score = (float)hp;
        else score = (head - localOrigin).Length();

        if (score < bestScore) {
            bestScore = score;
            bestAng = ang;
            found = true;
            snprintf(g_cfg->lastTarget, sizeof(g_cfg->lastTarget), "#%d", i);
        }
    }

    if (found) {
        float smooth = g_cfg->aimSmooth.load();
        QAngle finalAng = SmoothAngle(view, bestAng, smooth);
        mem::Write(clientState + g_off.dwClientState_ViewAngles, finalAng);
    }
}

inline void DoTriggerbot(uintptr_t clientBase) {
    if (!g_cfg || !g_cfg->triggerbot) return;
    if (g_cfg->keyAim.load() != 0 && !keybind::Down(g_cfg->keyAim.load()))
        return;

    uintptr_t local = mem::Read<uintptr_t>(clientBase + g_off.dwLocalPlayer);
    if (!local) return;
    int crossId = mem::Read<int>(local + g_off.m_iCrosshairId);
    if (crossId > 0 && crossId <= 64) {
        // legacy: write +attack via force (placeholder)
        // real CreateMove hook preferred
    }
}

inline void DoBhop(uintptr_t clientBase) {
    if (!g_cfg || !g_cfg->bhop) return;
    uintptr_t local = mem::Read<uintptr_t>(clientBase + g_off.dwLocalPlayer);
    if (!local) return;
    int flags = mem::Read<int>(local + g_off.m_fFlags);
    // FL_ONGROUND = 1 << 0
    if (flags & 1) {
        // force jump write would go here (dwForceJump)
    }
}

} // namespace features
