#include "gui.hpp"
#include "imgui.h"
#include <cmath>
#include <algorithm>

static float menuAlpha = 0.0f;
static float menuScale = 0.85f;
static bool  targetOpen = false;

void InitGuiStyle() {
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 12.0f;
    style.ChildRounding = 8.0f;
    style.FrameRounding = 6.0f;
    style.PopupRounding = 8.0f;
    style.ScrollbarRounding = 8.0f;
    style.GrabRounding = 6.0f;
    style.TabRounding = 6.0f;
    style.WindowPadding = ImVec2(16, 16);
    style.FramePadding = ImVec2(10, 6);
    style.ItemSpacing = ImVec2(10, 8);
    style.WindowBorderSize = 0.0f;
    style.FrameBorderSize = 0.0f;

    ImVec4* c = style.Colors;
    c[ImGuiCol_WindowBg]           = ImVec4(0.08f, 0.08f, 0.10f, 0.94f);
    c[ImGuiCol_ChildBg]            = ImVec4(0.10f, 0.10f, 0.13f, 0.80f);
    c[ImGuiCol_PopupBg]            = ImVec4(0.10f, 0.10f, 0.12f, 0.96f);
    c[ImGuiCol_Border]             = ImVec4(0.25f, 0.25f, 0.30f, 0.40f);
    c[ImGuiCol_FrameBg]            = ImVec4(0.15f, 0.15f, 0.18f, 1.00f);
    c[ImGuiCol_FrameBgHovered]     = ImVec4(0.20f, 0.20f, 0.25f, 1.00f);
    c[ImGuiCol_FrameBgActive]      = ImVec4(0.25f, 0.25f, 0.30f, 1.00f);
    c[ImGuiCol_TitleBg]            = ImVec4(0.08f, 0.08f, 0.10f, 1.00f);
    c[ImGuiCol_TitleBgActive]      = ImVec4(0.12f, 0.12f, 0.15f, 1.00f);
    c[ImGuiCol_CheckMark]          = ImVec4(0.95f, 0.35f, 0.40f, 1.00f);
    c[ImGuiCol_SliderGrab]         = ImVec4(0.90f, 0.30f, 0.35f, 1.00f);
    c[ImGuiCol_SliderGrabActive]   = ImVec4(1.00f, 0.40f, 0.45f, 1.00f);
    c[ImGuiCol_Button]             = ImVec4(0.90f, 0.25f, 0.30f, 0.70f);
    c[ImGuiCol_ButtonHovered]      = ImVec4(0.95f, 0.35f, 0.40f, 0.90f);
    c[ImGuiCol_ButtonActive]       = ImVec4(1.00f, 0.45f, 0.50f, 1.00f);
    c[ImGuiCol_Header]             = ImVec4(0.90f, 0.25f, 0.30f, 0.40f);
    c[ImGuiCol_HeaderHovered]      = ImVec4(0.90f, 0.25f, 0.30f, 0.60f);
    c[ImGuiCol_HeaderActive]       = ImVec4(0.90f, 0.25f, 0.30f, 0.80f);
    c[ImGuiCol_Tab]                = ImVec4(0.15f, 0.15f, 0.18f, 1.00f);
    c[ImGuiCol_TabHovered]         = ImVec4(0.90f, 0.30f, 0.35f, 0.70f);
    c[ImGuiCol_TabActive]          = ImVec4(0.90f, 0.25f, 0.30f, 0.90f);
    c[ImGuiCol_Text]               = ImVec4(0.95f, 0.95f, 0.97f, 1.00f);
}

void RenderMenu(Settings& settings, float deltaTime) {
    targetOpen = settings.menuOpen.load();

    // smooth fade + scale animation
    const float speed = 8.0f;
    float targetA = targetOpen ? 1.0f : 0.0f;
    float targetS = targetOpen ? 1.0f : 0.85f;

    menuAlpha += (targetA - menuAlpha) * std::min(1.0f, speed * deltaTime);
    menuScale += (targetS - menuScale) * std::min(1.0f, speed * deltaTime);

    if (menuAlpha < 0.01f && !targetOpen) return;

    ImGui::SetNextWindowBgAlpha(menuAlpha * 0.94f);
    ImGui::SetNextWindowSize(ImVec2(420 * menuScale, 380 * menuScale), ImGuiCond_Always);
    ImGui::SetNextWindowPos(ImVec2(ImGui::GetIO().DisplaySize.x * 0.5f,
                                   ImGui::GetIO().DisplaySize.y * 0.5f),
                            ImGuiCond_Always, ImVec2(0.5f, 0.5f));

    ImGuiWindowFlags flags = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse |
                             ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse;
    if (!targetOpen) flags |= ImGuiWindowFlags_NoInputs;

    ImGui::Begin("VarDLL", nullptr, flags);

    ImGui::PushStyleVar(ImGuiStyleVar_Alpha, menuAlpha);

    if (ImGui::BeginTabBar("##tabs", ImGuiTabBarFlags_None)) {
        if (ImGui::BeginTabItem("Aimbot")) {
            bool silent = settings.silentAimEnabled.load();
            if (ImGui::Checkbox("Silent Aim", &silent))
                settings.silentAimEnabled = silent;

            float fov = settings.aimFov.load();
            if (ImGui::SliderFloat("FOV", &fov, 0.5f, 30.0f, "%.1f"))
                settings.aimFov = fov;

            int bone = settings.aimBone.load();
            const char* bones[] = { "Head", "Neck", "Chest", "Pelvis" };
            int boneIdx = (bone == 8) ? 0 : (bone == 7) ? 1 : (bone == 6) ? 2 : 3;
            if (ImGui::Combo("Bone", &boneIdx, bones, 4)) {
                settings.aimBone = (boneIdx == 0) ? 8 : (boneIdx == 1) ? 7 : (boneIdx == 2) ? 6 : 0;
            }
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Visuals")) {
            bool esp = settings.espEnabled.load();
            if (ImGui::Checkbox("Glow ESP", &esp))
                settings.espEnabled = esp;

            ImGui::ColorEdit4("ESP Color", settings.espColor,
                              ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar);
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Misc")) {
            ImGui::Text("Insert  - toggle menu");
            ImGui::Text("Delete  - quit overlay");
            ImGui::Separator();
            ImGui::TextColored(ImVec4(0.9f, 0.3f, 0.35f, 1.0f), "VarDLL  •  absolute gorilla");
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }

    ImGui::PopStyleVar();
    ImGui::End();
}
