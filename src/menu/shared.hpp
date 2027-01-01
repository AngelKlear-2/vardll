#pragma once
#include <atomic>
#include <cstdint>

// Simple shared settings between injected lib and external menu
// In real use replace with shm / socket / mapped file.
// For demo we use a small binary file in /tmp.

struct Settings {
    std::atomic<bool> espEnabled{true};
    std::atomic<bool> silentAimEnabled{true};
    std::atomic<float> aimFov{5.0f};
    std::atomic<int> aimBone{8};          // 8 = head
    std::atomic<bool> menuOpen{false};
    std::atomic<bool> running{true};

    // colors
    float espColor[4] = {1.0f, 0.25f, 0.25f, 0.85f};
};

inline const char* SETTINGS_PATH = "/tmp/vardll_settings.bin";
