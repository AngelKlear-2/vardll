#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <unistd.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <cstring>
#include <cctype>

namespace mem {

struct ModuleInfo {
    uintptr_t base = 0;
    uintptr_t end  = 0;
    std::string path;
};

inline ModuleInfo GetModule(const char* name) {
    ModuleInfo info;
    std::ifstream maps("/proc/self/maps");
    std::string line;
    while (std::getline(maps, line)) {
        if (line.find(name) == std::string::npos) continue;
        uintptr_t start = 0, end = 0;
        sscanf(line.c_str(), "%lx-%lx", &start, &end);
        info.base = start;
        info.end  = end;
        size_t pos = line.find('/');
        if (pos != std::string::npos)
            info.path = line.substr(pos);
        break;
    }
    return info;
}

template<typename T>
T Read(uintptr_t addr) {
    if (!addr) return T{};
    return *reinterpret_cast<T*>(addr);
}

template<typename T>
bool Write(uintptr_t addr, const T& val) {
    if (!addr) return false;
    *reinterpret_cast<T*>(addr) = val;
    return true;
}

inline uintptr_t PatternScan(uintptr_t start, size_t size, const char* pattern) {
    auto parse = [](const char* pat) {
        std::vector<int> bytes;
        const char* p = pat;
        while (*p) {
            if (*p == '?') {
                bytes.push_back(-1);
                ++p;
                if (*p == '?') ++p;
            } else if (isxdigit((unsigned char)*p)) {
                char* endp = nullptr;
                bytes.push_back(strtoul(p, &endp, 16));
                p = endp;
            } else ++p;
        }
        return bytes;
    };

    auto bytes = parse(pattern);
    if (bytes.empty() || size < bytes.size()) return 0;

    const uint8_t* data = reinterpret_cast<const uint8_t*>(start);
    for (size_t i = 0; i <= size - bytes.size(); ++i) {
        bool match = true;
        for (size_t j = 0; j < bytes.size(); ++j) {
            if (bytes[j] != -1 && data[i + j] != static_cast<uint8_t>(bytes[j])) {
                match = false;
                break;
            }
        }
        if (match) return start + i;
    }
    return 0;
}

inline bool Validate(uintptr_t addr, const void* expected, size_t len) {
    if (!addr || !expected) return false;
    return memcmp(reinterpret_cast<void*>(addr), expected, len) == 0;
}

} // namespace mem
