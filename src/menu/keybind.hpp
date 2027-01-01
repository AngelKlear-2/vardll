#pragma once
#include <X11/Xlib.h>
#include <X11/keysym.h>
#include <string>
#include <unordered_map>

namespace keybind {

inline std::unordered_map<int, const char*> keyNames = {
    {XK_Insert, "Insert"}, {XK_Delete, "Delete"}, {XK_Home, "Home"}, {XK_End, "End"},
    {XK_Prior, "PgUp"}, {XK_Next, "PgDn"}, {XK_F1, "F1"}, {XK_F2, "F2"}, {XK_F3, "F3"},
    {XK_F4, "F4"}, {XK_F5, "F5"}, {XK_F6, "F6"}, {XK_F7, "F7"}, {XK_F8, "F8"},
    {XK_F9, "F9"}, {XK_F10, "F10"}, {XK_F11, "F11"}, {XK_F12, "F12"},
    {XK_Shift_L, "LShift"}, {XK_Control_L, "LCtrl"}, {XK_Alt_L, "LAlt"},
    {XK_space, "Space"}, {XK_Return, "Enter"}, {XK_Escape, "Esc"},
    {XK_a, "A"}, {XK_b, "B"}, {XK_c, "C"}, {XK_d, "D"}, {XK_e, "E"},
    {XK_f, "F"}, {XK_g, "G"}, {XK_h, "H"}, {XK_i, "I"}, {XK_j, "J"},
    {XK_k, "K"}, {XK_l, "L"}, {XK_m, "M"}, {XK_n, "N"}, {XK_o, "O"},
    {XK_p, "P"}, {XK_q, "Q"}, {XK_r, "R"}, {XK_s, "S"}, {XK_t, "T"},
    {XK_u, "U"}, {XK_v, "V"}, {XK_w, "W"}, {XK_x, "X"}, {XK_y, "Y"}, {XK_z, "Z"},
    {XK_1, "1"}, {XK_2, "2"}, {XK_3, "3"}, {XK_4, "4"}, {XK_5, "5"},
    {XK_6, "6"}, {XK_7, "7"}, {XK_8, "8"}, {XK_9, "9"}, {XK_0, "0"},
    {XK_Mouse_Button1, "M1"}, {XK_Mouse_Button2, "M2"}, {XK_Mouse_Button3, "M3"}
};

inline const char* Name(int keysym) {
    auto it = keyNames.find(keysym);
    if (it != keyNames.end()) return it->second;
    return "?";
}

// returns keysym when a key is pressed, 0 otherwise
// call every frame while waiting for bind
inline int Capture() {
    Display* dpy = XOpenDisplay(nullptr);
    if (!dpy) return 0;
    char keys[32];
    XQueryKeymap(dpy, keys);
    for (int kc = 8; kc < 256; ++kc) {
        if (keys[kc / 8] & (1 << (kc % 8))) {
            KeySym ks = XKeycodeToKeysym(dpy, kc, 0);
            if (ks != NoSymbol && ks != XK_Insert && ks != XK_Delete) {
                XCloseDisplay(dpy);
                return (int)ks;
            }
        }
    }
    XCloseDisplay(dpy);
    return 0;
}

inline bool Down(int keysym) {
    if (keysym == 0) return true; // always
    Display* dpy = XOpenDisplay(nullptr);
    if (!dpy) return false;
    char keys[32];
    XQueryKeymap(dpy, keys);
    KeyCode kc = XKeysymToKeycode(dpy, keysym);
    bool down = kc && (keys[kc / 8] & (1 << (kc % 8)));
    XCloseDisplay(dpy);
    return down;
}

} // namespace keybind
