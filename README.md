# VarDLL

CSGO Legacy (csgo_linux64) ESP + Silent Aim with high-quality Dear ImGui menu.
Built for CachyOS / Linux x64.

## Features
- Glow ESP (enemy red)
- Silent Aim (FOV based, head bone)
- Dear ImGui menu with smooth fade + scale animations
- Toggle menu: **Insert**
- Close / unload: **Delete**
- Tabs: Aimbot / Visuals / Misc

## Build (CachyOS / Arch)

```bash
sudo pacman -S --needed base-devel cmake glfw glew mesa libx11 libxrandr libxi libxcursor libxinerama

git clone --recursive https://github.com/AngelKlear-2/vardll.git
cd vardll
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . -j$(nproc)
```

Output: `libVarDLL.so` (inject) + `VarMenu` (external GUI overlay)

## Inject (ESP + Silent Aim)

```bash
# run game first, then:
sudo gdb -batch-silent -p $(pidof csgo_linux64) -ex "call (void*)__libc_dlopen_mode(\"$PWD/libVarDLL.so\", 2)"
```

## GUI (external overlay)

```bash
./VarMenu
```

- **Insert** — open / close menu (smooth anim)
- **Delete** — quit overlay

Menu talks to the injected lib via shared memory / simple file flag (see `shared.hpp`).

## Structure
```
├── CMakeLists.txt
├── src/
│   ├── VarDLL.cpp          # injected features (ESP + silent)
│   ├── menu/
│   │   ├── main.cpp        # external ImGui overlay
│   │   ├── gui.cpp / .hpp  # animated menu
│   │   └── shared.hpp      # settings bridge
│   └── offsets.hpp
└── third_party/imgui/      # (submodule or copy)
```

## Notes
- Offsets are for legacy CSGO (pre-CS2). Update if needed.
- External menu is X11 + GLFW + OpenGL3, transparent, click-through when closed.
- Absolute gorilla.
