#!/bin/bash
set -e
LIB="${1:-./build/libVarDLL.so}"
PROC="csgo_linux64"

if [[ ! -f "$LIB" ]]; then
    echo "[-] $LIB not found"
    exit 1
fi

PID=$(pidof "$PROC" || true)
if [[ -z "$PID" ]]; then
    echo "[-] $PROC not running"
    exit 1
fi

if grep -q "libVarDLL.so" /proc/$PID/maps 2>/dev/null; then
    echo "[!] already injected"
    exit 0
fi

echo "[*] injecting into $PROC ($PID)"
sudo gdb -batch-silent -p "$PID" \
    -ex "call (void*)__libc_dlopen_mode(\"$(realpath $LIB)\", 2)" \
    -ex "detach" \
    -ex "quit"

if grep -q "libVarDLL.so" /proc/$PID/maps 2>/dev/null; then
    echo "[+] injected"
else
    echo "[-] inject failed"
    exit 1
fi
