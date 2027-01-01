// External Dear ImGui overlay for VarDLL
#include "gui.hpp"
#include "shared.hpp"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>
#include <X11/Xlib.h>
#include <X11/keysym.h>
#include <fstream>
#include <chrono>
#include <thread>
#include <unistd.h>

static Settings g_settings;

void SaveSettings() {
    std::ofstream f(SETTINGS_PATH, std::ios::binary);
    if (!f) return;
    bool esp = g_settings.espEnabled.load();
    bool aim = g_settings.silentAimEnabled.load();
    float fov = g_settings.aimFov.load();
    int bone = g_settings.aimBone.load();
    f.write(reinterpret_cast<char*>(&esp), sizeof(esp));
    f.write(reinterpret_cast<char*>(&aim), sizeof(aim));
    f.write(reinterpret_cast<char*>(&fov), sizeof(fov));
    f.write(reinterpret_cast<char*>(&bone), sizeof(bone));
}

// simple key poll via X11 (works even when window not focused)
bool IsKeyDown(KeySym key) {
    Display* dpy = XOpenDisplay(nullptr);
    if (!dpy) return false;
    char keys[32];
    XQueryKeymap(dpy, keys);
    KeyCode kc = XKeysymToKeycode(dpy, key);
    bool down = (keys[kc / 8] & (1 << (kc % 8))) != 0;
    XCloseDisplay(dpy);
    return down;
}

int main() {
    if (!glfwInit()) return 1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_TRANSPARENT_FRAMEBUFFER, GLFW_TRUE);
    glfwWindowHint(GLFW_DECORATED, GLFW_FALSE);
    glfwWindowHint(GLFW_FLOATING, GLFW_TRUE);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

    const GLFWvidmode* mode = glfwGetVideoMode(glfwGetPrimaryMonitor());
    GLFWwindow* window = glfwCreateWindow(mode->width, mode->height, "VarMenu", nullptr, nullptr);
    if (!window) { glfwTerminate(); return 1; }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    // click-through when menu closed
    glfwSetWindowAttrib(window, GLFW_MOUSE_PASSTHROUGH, GLFW_TRUE);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    InitGuiStyle();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    bool lastInsert = false;
    bool lastDelete = false;

    auto lastTime = std::chrono::steady_clock::now();

    while (!glfwWindowShouldClose(window) && g_settings.running) {
        glfwPollEvents();

        // hotkeys (global via X11)
        bool insertDown = IsKeyDown(XK_Insert);
        bool deleteDown = IsKeyDown(XK_Delete);

        if (insertDown && !lastInsert) {
            g_settings.menuOpen = !g_settings.menuOpen.load();
            glfwSetWindowAttrib(window, GLFW_MOUSE_PASSTHROUGH,
                                g_settings.menuOpen ? GLFW_FALSE : GLFW_TRUE);
        }
        if (deleteDown && !lastDelete) {
            g_settings.running = false;
            break;
        }
        lastInsert = insertDown;
        lastDelete = deleteDown;

        auto now = std::chrono::steady_clock::now();
        float dt = std::chrono::duration<float>(now - lastTime).count();
        lastTime = now;

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        RenderMenu(g_settings, dt);

        // save settings every frame (simple)
        SaveSettings();

        ImGui::Render();
        int w, h;
        glfwGetFramebufferSize(window, &w, &h);
        glViewport(0, 0, w, h);
        glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
