#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include <fstream>
#include <unistd.h>
#include <sys/uio.h>
#include <dirent.h>
#include <cstring>

namespace proc {

inline pid_t FindPid(const char* name) {
    DIR* dir = opendir("/proc");
    if (!dir) return -1;
    struct dirent* ent;
    while ((ent = readdir(dir))) {
        if (ent->d_type != DT_DIR) continue;
        char* end = nullptr;
        long pid = strtol(ent->d_name, &end, 10);
        if (*end != '\0') continue;
        std::string path = std::string("/proc/") + ent->d_name + "/comm";
        std::ifstream f(path);
        std::string comm;
        if (f && std::getline(f, comm) && comm == name) {
            closedir(dir);
            return (pid_t)pid;
        }
    }
    closedir(dir);
    return -1;
}

inline bool Read(pid_t pid, uintptr_t addr, void* buf, size_t size) {
    if (pid <= 0 || !addr || !buf || !size) return false;
    struct iovec local{ buf, size };
    struct iovec remote{ reinterpret_cast<void*>(addr), size };
    ssize_t n = process_vm_readv(pid, &local, 1, &remote, 1, 0);
    return n == (ssize_t)size;
}

template<typename T>
T Read(pid_t pid, uintptr_t addr) {
    T val{};
    Read(pid, addr, &val, sizeof(T));
    return val;
}

inline bool Write(pid_t pid, uintptr_t addr, const void* buf, size_t size) {
    if (pid <= 0 || !addr || !buf || !size) return false;
    struct iovec local{ const_cast<void*>(buf), size };
    struct iovec remote{ reinterpret_cast<void*>(addr), size };
    ssize_t n = process_vm_writev(pid, &local, 1, &remote, 1, 0);
    return n == (ssize_t)size;
}

template<typename T>
bool Write(pid_t pid, uintptr_t addr, const T& val) {
    return Write(pid, addr, &val, sizeof(T));
}

struct ModuleInfo {
    uintptr_t base = 0;
    uintptr_t end = 0;
};

inline ModuleInfo GetModule(pid_t pid, const char* name) {
    ModuleInfo info;
    std::string path = "/proc/" + std::to_string(pid) + "/maps";
    std::ifstream maps(path);
    std::string line;
    while (std::getline(maps, line)) {
        if (line.find(name) == std::string::npos) continue;
        uintptr_t start = 0, end = 0;
        sscanf(line.c_str(), "%lx-%lx", &start, &end);
        info.base = start;
        info.end = end;
        break;
    }
    return info;
}

} // namespace proc
