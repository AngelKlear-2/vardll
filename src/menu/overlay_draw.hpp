#pragma once
#include "imgui.h"
#include "../core/shared_config.hpp"
#include "../core/memory.hpp"
#include "../core/offsets.hpp"
#include "../features/esp.hpp"
#include <cmath>
#include <vector>

namespace overlay {

struct ScreenPos {
    float x, y;
    bool onScreen;
};

inline bool WorldToScreen(const features::Vector& world, ScreenPos& out, const float* matrix, float width, float height) {
    float w = matrix[12] * world.x + matrix[13] * world.y + matrix[14] * world.z + matrix[15];
    if (w < 0.01f) { out.onScreen = false; return false; }
    float inv = 1.0f / w;
    float x = (matrix[0] * world.x + matrix[1] * world.y + matrix[2] * world.z + matrix[3]) * inv;
    float y = (matrix[4] * world.x + matrix[5] * world.y + matrix[6] * world.z + matrix[7]) * inv;
    out.x = (width * 0.5f) + (x * width * 0.5f);
    out.y = (height * 0.5f) - (y * height * 0.5f);
    out.onScreen = (out.x >= 0 && out.x <= width && out.y >= 0 && out.y <= height);
    return out.onScreen;
}

inline void DrawFOVCircle(float fov, float width, float height) {
    if (!g_cfg || !g_cfg->silentAim) return;
    // approximate screen radius from FOV (simple)
    float radius = (fov / 90.f) * (height * 0.45f);
    ImVec2 center(width * 0.5f, height * 0.5f);
    ImGui::GetBackgroundDrawList()->AddCircle(center, radius, IM_COL32(255, 80, 80, 120), 64, 1.5f);
}

inline void DrawBox(const ScreenPos& top, const ScreenPos& bottom, ImU32 col) {
    float h = bottom.y - top.y;
    float w = h * 0.45f;
    float x = top.x - w * 0.5f;
    ImGui::GetBackgroundDrawList()->AddRect(
        ImVec2(x, top.y), ImVec2(x + w, bottom.y),
        col, 0.f, 0, 1.6f);
}

inline void DrawHealthBar(const ScreenPos& top, const ScreenPos& bottom, int hp, int maxHp = 100) {
    float h = bottom.y - top.y;
    float w = h * 0.45f;
    float x = top.x - w * 0.5f - 6.f;
    float filled = h * (std::clamp(hp, 0, maxHp) / (float)maxHp);
    ImU32 bg = IM_COL32(20, 20, 20, 180);
    ImU32 fg = hp > 50 ? IM_COL32(40, 220, 80, 220) : (hp > 25 ? IM_COL32(220, 180, 40, 220) : IM_COL32(220, 50, 50, 220));
    ImGui::GetBackgroundDrawList()->AddRectFilled(ImVec2(x, top.y), ImVec2(x + 3.f, bottom.y), bg);
    ImGui::GetBackgroundDrawList()->AddRectFilled(ImVec2(x, bottom.y - filled), ImVec2(x + 3.f, bottom.y), fg);
}

inline void DrawSnapline(const ScreenPos& feet, float width, float height, ImU32 col) {
    ImGui::GetBackgroundDrawList()->AddLine(
        ImVec2(width * 0.5f, height),
        ImVec2(feet.x, feet.y),
        col, 1.2f);
}

// bone connections for skeleton (legacy CSGO bone ids)
static const int bonePairs[][2] = {
    {8, 7}, {7, 6}, {6, 5},          // head-neck-spine
    {6, 11}, {11, 12}, {12, 13},     // left arm
    {6, 4},  {4, 3},  {3, 2},        // right arm approx
    {5, 39}, {39, 40}, {40, 41},     // left leg
    {5, 70}, {70, 71}, {71, 72}      // right leg
};

inline void DrawSkeleton(uintptr_t ent, const float* matrix, float width, float height, ImU32 col) {
    for (auto& p : bonePairs) {
        features::Vector a = features::GetBonePos(ent, p[0]);
        features::Vector b = features::GetBonePos(ent, p[1]);
        if (a.Length() < 1.f || b.Length() < 1.f) continue;
        ScreenPos sa, sb;
        if (!WorldToScreen(a, sa, matrix, width, height)) continue;
        if (!WorldToScreen(b, sb, matrix, width, height)) continue;
        ImGui::GetBackgroundDrawList()->AddLine(ImVec2(sa.x, sa.y), ImVec2(sb.x, sb.y), col, 1.4f);
    }
}

inline void RenderEspOverlay(uintptr_t clientBase, float width, float height) {
    if (!g_cfg || !g_cfg->espEnabled) return;

    float matrix[16];
    // view matrix is 4x4 float at dwViewMatrix
    for (int i = 0; i < 16; ++i)
        matrix[i] = mem::Read<float>(clientBase + g_off.dwViewMatrix + i * 4);

    uintptr_t local = mem::Read<uintptr_t>(clientBase + g_off.dwLocalPlayer);
    if (!local) return;
    int localTeam = mem::Read<int>(local + g_off.m_iTeamNum);
    features::Vector localOrigin = mem::Read<features::Vector>(local + g_off.m_vecOrigin);

    DrawFOVCircle(g_cfg->aimFov.load(), width, height);

    for (int i = 1; i <= 64; ++i) {
        uintptr_t ent = mem::Read<uintptr_t>(clientBase + g_off.dwEntityList + i * 0x10);
        if (!ent || ent == local) continue;
        if (mem::Read<bool>(ent + g_off.m_bDormant)) continue;
        int hp = mem::Read<int>(ent + g_off.m_iHealth);
        if (hp <= 0) continue;
        int team = mem::Read<int>(ent + g_off.m_iTeamNum);
        if (team == localTeam) continue;

        features::Vector origin = mem::Read<features::Vector>(ent + g_off.m_vecOrigin);
        features::Vector head = features::GetBonePos(ent, 8);
        if (head.Length() < 1.f) head = {origin.x, origin.y, origin.z + 72.f};

        ScreenPos headS, feetS;
        if (!WorldToScreen(head, headS, matrix, width, height)) continue;
        if (!WorldToScreen(origin, feetS, matrix, width, height)) continue;

        bool spotted = mem::Read<bool>(ent + g_off.m_bSpotted);
        ImU32 col = spotted ? IM_COL32(50, 255, 80, 220) : IM_COL32(255, 60, 60, 220);

        if (g_cfg->boxEsp)
            DrawBox(headS, feetS, col);

        if (g_cfg->healthBar)
            DrawHealthBar(headS, feetS, hp);

        if (g_cfg->snaplines)
            DrawSnapline(feetS, width, height, col);

        if (g_cfg->skeletonEsp)
            DrawSkeleton(ent, matrix, width, height, col);

        if (g_cfg->distanceEsp || g_cfg->nameTags) {
            float dist = (origin - localOrigin).Length() * 0.0254f; // units to meters approx
            char buf[64];
            if (g_cfg->nameTags && g_cfg->distanceEsp)
                snprintf(buf, sizeof(buf), "[%.0fm]", dist);
            else if (g_cfg->distanceEsp)
                snprintf(buf, sizeof(buf), "%.0fm", dist);
            else
                buf[0] = 0;
            if (buf[0])
                ImGui::GetBackgroundDrawList()->AddText(ImVec2(headS.x - 15, headS.y - 16), col, buf);
        }
    }
}

} // namespace overlay
