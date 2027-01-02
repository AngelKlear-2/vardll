// VarDLL.cpp - injected core
#include "core/memory.hpp"
#include "core/offsets.hpp"
#include "core/shared_config.hpp"
#include "core/logger.hpp"
#include "features/esp.hpp"
#include "features/aimbot.hpp"
#include <pthread.h>
#include <unistd.h>
#include <dlfcn.h>
#include <cstdlib>
#include <string>

static uintptr_t clientBase = 0;
static uintptr_t engineBase = 0;

void MainThread() {
    if (!CreateShared()) {
        g_log.error("shared mem failed");
        return;
    }
    g_cfg->dllAttached = true;

    if (!g_off.Load("offsets.json")) {
        g_log.warn("offsets.json missing or invalid - using built-in fallbacks");
        g_off.dwClientState = 0x59F19C;
        g_off.dwLocalPlayer = 0xDEA964;
        g_off.dwEntityList = 0x4DFFF7C;
        g_off.dwGlowObjectManager = 0x535A9D8;
        g_off.dwViewMatrix = 0x4DF0D84;
        g_off.dwClientState_ViewAngles = 0x4D90;
    }

    auto modClient = mem::GetModule("client_client.so");
    auto modEngine = mem::GetModule("engine_client.so");
    clientBase = modClient.base;
    engineBase = modEngine.base;

    if (!clientBase || !engineBase) {
        g_log.error("modules not found");
        return;
    }
    g_log.info("client base: " + std::to_string(clientBase));
    g_log.info("engine base: " + std::to_string(engineBase));

    while (g_cfg && g_cfg->running) {
        features::DoGlow(clientBase);
        features::DoAntiFlash(clientBase);
        features::DoSilentAim(clientBase, engineBase);
        features::DoTriggerbot(clientBase);
        features::DoBhop(clientBase);

        uintptr_t local = mem::Read<uintptr_t>(clientBase + g_off.dwLocalPlayer);
        if (local)
            g_cfg->localHp = mem::Read<int>(local + g_off.m_iHealth);

        usleep(1500);
    }

    g_cfg->dllAttached = false;
}

__attribute__((constructor))
void OnLoad() {
    if (getenv("VARDLL_LOADED")) return;
    setenv("VARDLL_LOADED", "1", 1);

    pthread_t t;
    pthread_create(&t, nullptr, [](void*) -> void* {
        MainThread();
        return nullptr;
    }, nullptr);
    pthread_detach(t);
}

__attribute__((destructor))
void OnUnload() {
    if (g_cfg) g_cfg->running = false;
}
