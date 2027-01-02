#include "gui.hpp"
#include "config.hpp"
#include "keybind.hpp"
#include "../core/shared_config.hpp"
#include "imgui.h"
#include <cmath>
#include <algorithm>
#include <cstring>
#include <vector>
#include <string>

static float menuAlpha = 0.0f;
static float menuScale = 0.85f;
static char profileName[64] = "default";
static int selectedProfile = 0;
static std::vector<std::string> profiles;

static char toastMsg[128] = {};
static float toastTimer = 0.f;

static bool waitingAimKey = false;
static bool waitingPanicKey = false;

void ShowToast(const char* msg) {
    strncpy(toastMsg, msg, sizeof(toastMsg) - 1);
    toastTimer = 2.2f;
}

void InitGuiStyle() {
    ImGuiStyle& s = ImGui::GetStyle();
    s.WindowRounding = 12.f;
    s.ChildRounding = 8.f;
    s.FrameRounding = 6.f;
    s.GrabRounding = 6.f;
    s.TabRounding = 6.f;
    s.WindowPadding = ImVec2(14, 14);
    s.FramePadding = ImVec2(8, 5);
    s.ItemSpacing = ImVec2(8, 6);
    s.WindowBorderSize = 0.f;

    ImVec4* c = s.Colors;
    c[ImGuiCol_WindowBg]        = ImVec4(0.07f, 0.07f, 0.09f, 0.96f);
    c[ImGuiCol_ChildBg]         = ImVec4(0.09f, 0.09f, 0.11f, 0.70f);
    c[ImGuiCol_FrameBg]         = ImVec4(0.14f, 0.14f, 0.17f, 1.f);
    c[ImGuiCol_FrameBgHovered]  = ImVec4(0.20f, 0.20f, 0.24f, 1.f);
    c[ImGuiCol_FrameBgActive]   = ImVec4(0.25f, 0.25f, 0.30f, 1.f);
    c[ImGuiCol_CheckMark]       = ImVec4(0.95f, 0.32f, 0.38f, 1.f);
    c[ImGuiCol_SliderGrab]      = ImVec4(0.90f, 0.28f, 0.34f, 1.f);
    c[ImGuiCol_SliderGrabActive]= ImVec4(1.00f, 0.40f, 0.45f, 1.f);
    c[ImGuiCol_Button]          = ImVec4(0.90f, 0.25f, 0.30f, 0.65f);
    c[ImGuiCol_ButtonHovered]   = ImVec4(0.95f, 0.35f, 0.40f, 0.85f);
    c[ImGuiCol_ButtonActive]    = ImVec4(1.00f, 0.45f, 0.50f, 1.f);
    c[ImGuiCol_Header]          = ImVec4(0.90f, 0.25f, 0.30f, 0.35f);
    c[ImGuiCol_HeaderHovered]   = ImVec4(0.90f, 0.25f, 0.30f, 0.55f);
    c[ImGuiCol_HeaderActive]    = ImVec4(0.90f, 0.25f, 0.30f, 0.75f);
    c[ImGuiCol_Tab]             = ImVec4(0.12f, 0.12f, 0.15f, 1.f);
    c[ImGuiCol_TabHovered]      = ImVec4(0.90f, 0.30f, 0.35f, 0.70f);
#ifdef ImGuiCol_TabSelected
    c[ImGuiCol_TabSelected]     = ImVec4(0.90f, 0.25f, 0.30f, 0.90f);
#else
    c[ImGuiCol_TabActive]       = ImVec4(0.90f, 0.25f, 0.30f, 0.90f);
#endif
    c[ImGuiCol_Text]            = ImVec4(0.95f, 0.95f, 0.97f, 1.f);
}

void RenderMenu(float deltaTime) {
    if (!g_cfg) return;

    if (waitingAimKey) {
        int k = keybind::Capture();
        if (k) {
            g_cfg->keyAim = k;
            waitingAimKey = false;
            ShowToast("Aim key set");
        }
    }
    if (waitingPanicKey) {
        int k = keybind::Capture();
        if (k) {
            g_cfg->keyPanic = k;
            waitingPanicKey = false;
            ShowToast("Panic key set");
        }
    }

    bool target = g_cfg->menuOpen.load();
    const float speed = 9.0f;
    menuAlpha += ((target ? 1.f : 0.f) - menuAlpha) * std::min(1.f, speed * deltaTime);
    menuScale += ((target ? 1.f : 0.85f) - menuScale) * std::min(1.f, speed * deltaTime);

    if (toastTimer > 0.f) {
        toastTimer -= deltaTime;
        ImGui::SetNextWindowPos(ImVec2(ImGui::GetIO().DisplaySize.x * 0.5f, 40), ImGuiCond_Always, ImVec2(0.5f, 0.f));
        ImGui::SetNextWindowBgAlpha(0.85f);
        ImGui::Begin("##toast", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoInputs);
        ImGui::TextColored(ImVec4(0.95f, 0.4f, 0.4f, 1.f), "%s", toastMsg);
        ImGui::End();
    }

    if (menuAlpha < 0.01f && !target) return;

    ImGui::SetNextWindowBgAlpha(menuAlpha * 0.96f);
    ImGui::SetNextWindowSize(ImVec2(490 * menuScale, 480 * menuScale), ImGuiCond_Always);
    ImGui::SetNextWindowPos(ImVec2(ImGui::GetIO().DisplaySize.x * 0.5f,
                                   ImGui::GetIO().DisplaySize.y * 0.5f),
                            ImGuiCond_Always, ImVec2(0.5f, 0.5f));

    ImGuiWindowFlags flags = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse |
                             ImGuiWindowFlags_NoScrollbar;
    if (!target) flags |= ImGuiWindowFlags_NoInputs;

    ImGui::Begin("VarDLL", nullptr, flags);
    ImGui::PushStyleVar(ImGuiStyleVar_Alpha, menuAlpha);

    ImGui::TextColored(g_cfg->dllAttached ? ImVec4(0.3f,1.f,0.4f,1.f) : ImVec4(1.f,0.3f,0.3f,1.f),
                       g_cfg->dllAttached ? "DLL attached" : "DLL not attached");
    ImGui::SameLine();
    ImGui::Text(" | HP %d | FPS %.0f", g_cfg->localHp.load(), g_cfg->gameFps.load());
    if (g_cfg->lastTarget[0])
        ImGui::Text("Target: %s", g_cfg->lastTarget);

    ImGui::Separator();

    if (ImGui::BeginTabBar("##main")) {
        if (ImGui::BeginTabItem("Aimbot")) {
            bool v = g_cfg->silentAim; if (ImGui::Checkbox("Silent Aim", &v)) { g_cfg->silentAim = v; ShowToast(v ? "Silent Aim ON" : "Silent Aim OFF"); }
            v = g_cfg->aimVisibleOnly; if (ImGui::Checkbox("Visible Only", &v)) g_cfg->aimVisibleOnly = v;
            v = g_cfg->rcs; if (ImGui::Checkbox("RCS", &v)) g_cfg->rcs = v;
            v = g_cfg->triggerbot; if (ImGui::Checkbox("Triggerbot", &v)) g_cfg->triggerbot = v;

            float f = g_cfg->aimFov; if (ImGui::SliderFloat("FOV", &f, 0.5f, 20.f, "%.1f")) g_cfg->aimFov = f;
            f = g_cfg->aimSmooth; if (ImGui::SliderFloat("Smooth", &f, 1.f, 15.f, "%.1f")) g_cfg->aimSmooth = f;

            int bone = g_cfg->aimBone;
            const char* bones[] = {"Head","Neck","Chest","Pelvis"};
            int idx = (bone==8)?0:(bone==7)?1:(bone==6)?2:3;
            if (ImGui::Combo("Bone", &idx, bones, 4))
                g_cfg->aimBone = (idx==0)?8:(idx==1)?7:(idx==2)?6:0;

            int mode = g_cfg->targetMode;
            const char* modes[] = {"Closest Crosshair","Lowest HP","Closest Distance"};
            if (ImGui::Combo("Target", &mode, modes, 3)) g_cfg->targetMode = mode;

            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Visuals")) {
            bool v = g_cfg->espEnabled; if (ImGui::Checkbox("Master ESP", &v)) g_cfg->espEnabled = v;
            v = g_cfg->boxEsp; if (ImGui::Checkbox("Box", &v)) g_cfg->boxEsp = v;
            v = g_cfg->skeletonEsp; if (ImGui::Checkbox("Skeleton", &v)) g_cfg->skeletonEsp = v;
            v = g_cfg->snaplines; if (ImGui::Checkbox("Snaplines", &v)) g_cfg->snaplines = v;
            v = g_cfg->healthBar; if (ImGui::Checkbox("Health Bar", &v)) g_cfg->healthBar = v;
            v = g_cfg->nameTags; if (ImGui::Checkbox("Tags", &v)) g_cfg->nameTags = v;
            v = g_cfg->distanceEsp; if (ImGui::Checkbox("Distance", &v)) g_cfg->distanceEsp = v;
            v = g_cfg->radarHack; if (ImGui::Checkbox("Radar", &v)) g_cfg->radarHack = v;
            v = g_cfg->antiFlash; if (ImGui::Checkbox("Anti Flash", &v)) g_cfg->antiFlash = v;

            ImGui::ColorEdit4("ESP", g_cfg->espColor, ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar);
            ImGui::ColorEdit4("Visible", g_cfg->visibleColor, ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar);
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Misc")) {
            bool v = g_cfg->bhop; if (ImGui::Checkbox("Bhop", &v)) { g_cfg->bhop = v; ShowToast(v ? "Bhop ON" : "Bhop OFF"); }
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Binds")) {
            ImGui::Text("Menu   : Insert");
            ImGui::Text("Unload : Delete");
            ImGui::Spacing();

            ImGui::Text("Aim key:");
            ImGui::SameLine();
            if (waitingAimKey) {
                ImGui::Button("... press key ...", ImVec2(140, 0));
            } else {
                char buf[32];
                snprintf(buf, sizeof(buf), "%s", keybind::Name(g_cfg->keyAim.load()));
                if (ImGui::Button(buf, ImVec2(140, 0))) waitingAimKey = true;
            }
            ImGui::SameLine();
            if (ImGui::Button("Clear##aim")) { g_cfg->keyAim = 0; ShowToast("Aim key cleared"); }

            ImGui::Text("Panic key:");
            ImGui::SameLine();
            if (waitingPanicKey) {
                ImGui::Button("... press key ...", ImVec2(140, 0));
            } else {
                char buf[32];
                snprintf(buf, sizeof(buf), "%s", keybind::Name(g_cfg->keyPanic.load()));
                if (ImGui::Button(buf, ImVec2(140, 0))) waitingPanicKey = true;
            }
            ImGui::SameLine();
            if (ImGui::Button("Clear##panic")) { g_cfg->keyPanic = 0; ShowToast("Panic key cleared"); }

            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Config")) {
            ImGui::InputText("Profile", profileName, sizeof(profileName));
            if (ImGui::Button("Save")) {
                if (config::SaveProfile(profileName)) {
                    ShowToast("Config saved");
                    profiles = config::ListProfiles();
                }
            }
            ImGui::SameLine();
            if (ImGui::Button("Load")) {
                if (config::LoadProfile(profileName))
                    ShowToast("Config loaded");
            }
            ImGui::SameLine();
            if (ImGui::Button("Refresh")) profiles = config::ListProfiles();

            if (profiles.empty()) profiles = config::ListProfiles();

            if (ImGui::BeginListBox("##profiles", ImVec2(-1, 120))) {
                for (size_t i = 0; i < profiles.size(); ++i) {
                    bool sel = (selectedProfile == (int)i);
                    if (ImGui::Selectable(profiles[i].c_str(), sel)) {
                        selectedProfile = (int)i;
                        strncpy(profileName, profiles[i].c_str(), sizeof(profileName) - 1);
                    }
                }
                ImGui::EndListBox();
            }
            ImGui::EndTabItem();
        }

        ImGui::EndTabBar();
    }

    ImGui::PopStyleVar();
    ImGui::End();
}
