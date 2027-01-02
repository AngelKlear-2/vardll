#pragma once
#include <fstream>
#include <mutex>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <string>

class Logger {
    std::ofstream file;
    std::mutex mtx;
public:
    Logger(const char* path = "/tmp/vardll.log") {
        file.open(path, std::ios::app);
    }
    void log(const char* level, const std::string& msg) {
        std::lock_guard<std::mutex> lock(mtx);
        if (!file.is_open()) return;
        auto now = std::chrono::system_clock::now();
        auto t = std::chrono::system_clock::to_time_t(now);
        file << std::put_time(std::localtime(&t), "%H:%M:%S")
             << " [" << level << "] " << msg << std::endl;
    }
    void info(const std::string& m)  { log("INFO", m); }
    void warn(const std::string& m)  { log("WARN", m); }
    void error(const std::string& m) { log("ERR ", m); }
};

inline Logger g_log;
