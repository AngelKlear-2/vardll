# VarDLL

CSGO Legacy (csgo_linux64) ESP + Silent Aim + full menu for Linux / CachyOS.

## Status
Part 1 — Resilience + IPC  
Part 2 — Aimbot + ESP features  
Part 3 — Overlay drawing + Config profiles + Toasts  

## Features
- Pattern scan ready + `/proc/self/maps`
- JSON offsets (`offsets.json`)
- Shared memory IPC
- Glow + Box + Skeleton + Snaplines + Health bar + Distance
- FOV circle on overlay
- Humanized silent aim (smooth + noise) + RCS
- Radar, anti-flash, bhop stub, triggerbot stub
- Config profiles (save/load)
- Toast notifications
- Insert / Delete hotkeys
- Double-inject protection

## Build
```bash
sudo pacman -S --needed base-devel cmake glfw mesa libx11
git clone https://github.com/AngelKlear-2/vardll.git
cd vardll
# place Dear ImGui in third_party/imgui
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . -j$(nproc)
```

## Run
```bash
chmod +x inject.sh
./inject.sh
./build/VarMenu
```

Insert = menu  
Delete = unload

absolute gorilla
