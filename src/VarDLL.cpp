// VarDLL.cpp - injected ESP + Silent Aim
#include "offsets.hpp"
#include "menu/shared.hpp"
#include <cstdint>
#include <cmath>
#include <cstring>
#include <dlfcn.h>
#include <link.h>
#include <unistd.h>
#include <pthread.h>
#include <fstream>
#include <atomic>

using namespace std;

struct Vector {
    float x, y, z;
    Vector() : x(0), y(0), z(0) {}
    Vector(float X, float Y, float Z) : x(X), y(Y), z(Z) {}
    Vector operator-(const Vector& o) const { return {x-o.x, y-o.y, z-o.z}; }
    float Length() const { return sqrtf(x*x + y*y + z*z); }
};

struct QAngle {
    float pitch, yaw, roll;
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

uintptr_t clientBase = 0;
uintptr_t engineBase = 0;
Settings g_settings;

uintptr_t GetModuleBase(const char* name) {
    void* handle = dlopen(name, RTLD_NOLOAD | RTLD_NOW);
    if (!handle) return 0;
    struct link_map* map = nullptr;
    dlinfo(handle, RTLD_DI_LINKMAP, &map);
    dlclose(handle);
    return map ? (uintptr_t)map->l_addr : 0;
}

template<typename T>
T Read(uintptr_t addr) { return *reinterpret_cast<T*>(addr); }

template<typename T>
void Write(uintptr_t addr, T val) { *reinterpret_cast<T*>(addr) = val; }

Vector GetBonePos(uintptr_t entity, int bone) {
    uintptr_t boneMatrix = Read<uintptr_t>(entity + Offsets::m_dwBoneMatrix);
    if (!boneMatrix) return {};
    Matrix3x4 mat = Read<Matrix3x4>(boneMatrix + 0x30 * bone);
    return {mat.m[0][3], mat.m[1][3], mat.m[2][3]};
}

float GetFov(const QAngle& view, const QAngle& aim) {
    float dp = aim.pitch - view.pitch;
    float dy = aim.yaw - view.yaw;
    if (dy > 180.f) dy -= 360.f;
    if (dy < -180.f) dy += 360.f;
    return sqrtf(dp*dp + dy*dy);
}

QAngle CalcAngle(const Vector& src, const Vector& dst) {
    Vector delta = dst - src;
    float hyp = sqrtf(delta.x*delta.x + delta.y*delta.y);
    QAngle ang;
    ang.pitch = -atan2f(delta.z, hyp) * (180.f / 3.14159265f);
    ang.yaw   =  atan2f(delta.y, delta.x) * (180.f / 3.14159265f);
    ang.roll  = 0.f;
    return ang;
}

void LoadSettings() {
    ifstream f(SETTINGS_PATH, ios::binary);
    if (!f) return;
    // simple binary dump of the atomics we care about
    bool esp, aim;
    float fov;
    int bone;
    f.read(reinterpret_cast<char*>(&esp), sizeof(esp));
    f.read(reinterpret_cast<char*>(&aim), sizeof(aim));
    f.read(reinterpret_cast<char*>(&fov), sizeof(fov));
    f.read(reinterpret_cast<char*>(&bone), sizeof(bone));
    if (f) {
        g_settings.espEnabled = esp;
        g_settings.silentAimEnabled = aim;
        g_settings.aimFov = fov;
        g_settings.aimBone = bone;
    }
}

void DoGlow() {
    if (!g_settings.espEnabled) return;
    uintptr_t local = Read<uintptr_t>(clientBase + Offsets::dwLocalPlayer);
    if (!local) return;
    int localTeam = Read<int>(local + Offsets::m_iTeamNum);

    uintptr_t glowMgr = Read<uintptr_t>(clientBase + Offsets::dwGlowObjectManager);
    if (!glowMgr) return;

    for (int i = 1; i <= 64; ++i) {
        uintptr_t ent = Read<uintptr_t>(clientBase + Offsets::dwEntityList + i * 0x10);
        if (!ent || ent == local) continue;
        if (Read<bool>(ent + Offsets::m_bDormant)) continue;
        int hp = Read<int>(ent + Offsets::m_iHealth);
        if (hp <= 0) continue;
        int team = Read<int>(ent + Offsets::m_iTeamNum);
        if (team == localTeam) continue;

        int glowIdx = Read<int>(ent + Offsets::m_iGlowIndex);
        auto* glow = reinterpret_cast<GlowObjectDefinition*>(glowMgr + glowIdx * 0x38);
        if (!glow) continue;

        glow->r = g_settings.espColor[0];
        glow->g = g_settings.espColor[1];
        glow->b = g_settings.espColor[2];
        glow->a = g_settings.espColor[3];
        glow->renderWhenOccluded = true;
        glow->renderWhenUnoccluded = false;
        glow->fullBloom = false;
    }
}

void DoSilentAim() {
    if (!g_settings.silentAimEnabled) return;

    uintptr_t local = Read<uintptr_t>(clientBase + Offsets::dwLocalPlayer);
    if (!local) return;

    uintptr_t clientState = Read<uintptr_t>(engineBase + Offsets::dwClientState);
    if (!clientState) return;

    QAngle viewAngles = Read<QAngle>(clientState + Offsets::dwClientState_ViewAngles);
    Vector eyePos = Read<Vector>(local + Offsets::m_vecOrigin) + Read<Vector>(local + Offsets::m_vecViewOffset);

    float bestFov = g_settings.aimFov.load();
    QAngle bestAng{};
    bool found = false;
    int localTeam = Read<int>(local + Offsets::m_iTeamNum);

    for (int i = 1; i <= 64; ++i) {
        uintptr_t ent = Read<uintptr_t>(clientBase + Offsets::dwEntityList + i * 0x10);
        if (!ent || ent == local) continue;
        if (Read<bool>(ent + Offsets::m_bDormant)) continue;
        int hp = Read<int>(ent + Offsets::m_iHealth);
        if (hp <= 0) continue;
        int team = Read<int>(ent + Offsets::m_iTeamNum);
        if (team == localTeam) continue;

        Vector head = GetBonePos(ent, g_settings.aimBone.load());
        if (head.Length() < 1.f) continue;

        QAngle ang = CalcAngle(eyePos, head);
        float fov = GetFov(viewAngles, ang);
        if (fov < bestFov) {
            bestFov = fov;
            bestAng = ang;
            found = true;
        }
    }

    if (found) {
        Write<QAngle>(clientState + Offsets::dwClientState_ViewAngles, bestAng);
    }
}

void MainThread() {
    clientBase = GetModuleBase("client_client.so");
    engineBase = GetModuleBase("engine_client.so");
    if (!clientBase || !engineBase) return;

    while (g_settings.running) {
        LoadSettings();
        DoGlow();
        DoSilentAim();
        usleep(2000);
    }
}

__attribute__((constructor))
void OnLoad() {
    pthread_t t;
    pthread_create(&t, nullptr, [](void*) -> void* {
        MainThread();
        return nullptr;
    }, nullptr);
    pthread_detach(t);
}

__attribute__((destructor))
void OnUnload() {
    g_settings.running = false;
}
