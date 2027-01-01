# VarDLL

CSGO Legacy (csgo_linux64) ESP + Silent Aim + full menu for Linux / CachyOS.

## Features (part 2)
- Pattern scan ready + `/proc/self/maps` module base
- JSON offsets (`offsets.json`) — no recompile needed
- Shared memory IPC (`/dev/shm/vardll_cfg`)
- Glow ESP + radar + anti-flash
- Humanized silent aim (smooth + noise)
- RCS, FOV, bone select, target modes
- Bhop, triggerbot stubs
- Dear ImGui menu (Insert / Delete)
- Double-inject protection
- Logger `/tmp/vardll.log`

## Build
```bash
sudo pacman -S --needed base-devel cmake glfw mesa libx11
git clone https://github.com/AngelKlear-2/vardll.git
cd vardll
# place Dear ImGui sources in third_party/imgui
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . -j$(nproc)
```

## Run
```bash
# terminal 1 — inject
chmod +x inject.sh
./inject.sh

# terminal 2 — menu
./build/VarMenu
```

Insert = menu  
Delete = unload

absolute gorilla
