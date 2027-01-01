#pragma once
#include <atomic>
#include <cstdint>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#include <cstring>

struct SharedConfig {
    std::atomic<bool> running{true};
    std::atomic<bool> menuOpen{false};
    std::atomic<bool> dllAttached{false};

    // ESP
    std::atomic<bool> espEnabled{true};
    std::atomic<bool> skeletonEsp{false};
    std::atomic<bool> boxEsp{true};
    std::atomic<bool> snaplines{false};
    std::atomic<bool> healthBar{true};
    std::atomic<bool> armorBar{false};
    std::atomic<bool> nameTags{true};
    std::atomic<bool> distanceEsp{true};
    std::atomic<bool> radarHack{false};
    std::atomic<bool> antiFlash{true};

    // Aim
    std::atomic<bool> silentAim{true};
    std::atomic<bool> aimVisibleOnly{true};
    std::atomic<bool> rcs{true};
    std::atomic<bool> triggerbot{false};
    std::atomic<bool> bhop{false};

    std::atomic<float> aimFov{4.5f};
    std::atomic<float> aimSmooth{3.5f};
    std::atomic<int>   aimBone{8};
    std::atomic<int>   targetMode{0}; // 0 crosshair, 1 low hp, 2 distance

    float espColor[4]{1.f, 0.25f, 0.25f, 0.85f};
    float visibleColor[4]{0.2f, 1.f, 0.3f, 0.85f};

    // keys (X11 keysyms)
    std::atomic<int> keyAim{0};
    std::atomic<int> keyPanic{0};
    std::atomic<int> keyMenu{0xFF63};   // Insert
    std::atomic<int> keyUnload{0xFFFF}; // Delete

    // status from dll
    std::atomic<float> gameFps{0.f};
    std::atomic<int>   localHp{0};
    char lastTarget[32]{};
};

inline SharedConfig* g_cfg = nullptr;

inline bool CreateShared() {
    int fd = shm_open("/vardll_cfg", O_CREAT | O_RDWR, 0666);
    if (fd < 0) return false;
    ftruncate(fd, sizeof(SharedConfig));
    void* ptr = mmap(nullptr, sizeof(SharedConfig), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    close(fd);
    if (ptr == MAP_FAILED) return false;
    g_cfg = static_cast<SharedConfig*>(ptr);
    return true;
}

inline void DestroyShared() {
    if (g_cfg) {
        munmap(g_cfg, sizeof(SharedConfig));
        g_cfg = nullptr;
    }
}
