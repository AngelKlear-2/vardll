// External Dear ImGui overlay + ESP drawing
#include "gui.hpp"
#include "overlay_draw.hpp"
#include "../core/shared_config.hpp"
#include "../core/memory.hpp"
#include "../core/offsets.hpp"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>
#include <X11/Xlib.h>
#include <X11/keysym.h>
#include <chrono>
#include <thread>
#include <unistd.h>

bool IsKeyDown(KeySym key) {
    Display* dpy = XOpenDisplay(nullptr);
    if (!dpy) return false;
    char keys[32];
    XQueryKeymap(dpy, keys);
    KeyCode kc = XKeysymToKeycode(dpy, key);
    bool down = kc && (keys[kc / 8] & (1 << (kc % 8)));
    XCloseDisplay(dpy);
    return down;
}

int main() {
    if (!CreateShared()) return 1;
    if (!g_off.Load("offsets.json")) {
        // fallbacks already in struct
    }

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

    // for overlay we need client base from the game process
    // since we are external we approximate via shared status for now
    // full external read would need process_vm_readv — kept simple

    while (!glfwWindowShouldClose(window) && g_cfg->running) {
        glfwPollEvents();

        bool insertDown = IsKeyDown(XK_Insert);
        bool deleteDown = IsKeyDown(XK_Delete);

        if (insertDown && !lastInsert) {
            g_cfg->menuOpen = !g_cfg->menuOpen.load();
            glfwSetWindowAttrib(window, GLFW_MOUSE_PASSTHROUGH,
                                g_cfg->menuOpen ? GLFW_FALSE : GLFW_TRUE);
        }
        if (deleteDown && !lastDelete) {
            g_cfg->running = false;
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

        // ESP drawing happens in injected side for now;
        // FOV circle always available from menu side
        int w, h;
        glfwGetFramebufferSize(window, &w, &h);
        overlay::DrawFOVCircle(g_cfg->aimFov.load(), (float)w, (float)h);

        RenderMenu(dt);

        ImGui::Render();
        glViewport(0, 0, w, h);
        glClearColor(0.f, 0.f, 0.f, 0.f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
        std::this_thread::sleep_for(std::chrono::milliseconds(6));
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
