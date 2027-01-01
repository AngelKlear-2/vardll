#pragma once
#include "../core/shared_config.hpp"
#include <string>
#include <fstream>
#include <vector>
#include <filesystem>

namespace config {

inline const char* CONFIG_DIR = "/tmp/vardll_configs";

inline void EnsureDir() {
    std::filesystem::create_directories(CONFIG_DIR);
}

inline bool SaveProfile(const std::string& name) {
    if (!g_cfg) return false;
    EnsureDir();
    std::string path = std::string(CONFIG_DIR) + "/" + name + ".cfg";
    std::ofstream f(path);
    if (!f) return false;

    f << "espEnabled=" << g_cfg->espEnabled.load() << "\n";
    f << "boxEsp=" << g_cfg->boxEsp.load() << "\n";
    f << "skeletonEsp=" << g_cfg->skeletonEsp.load() << "\n";
    f << "snaplines=" << g_cfg->snaplines.load() << "\n";
    f << "healthBar=" << g_cfg->healthBar.load() << "\n";
    f << "nameTags=" << g_cfg->nameTags.load() << "\n";
    f << "distanceEsp=" << g_cfg->distanceEsp.load() << "\n";
    f << "radarHack=" << g_cfg->radarHack.load() << "\n";
    f << "antiFlash=" << g_cfg->antiFlash.load() << "\n";
    f << "silentAim=" << g_cfg->silentAim.load() << "\n";
    f << "aimVisibleOnly=" << g_cfg->aimVisibleOnly.load() << "\n";
    f << "rcs=" << g_cfg->rcs.load() << "\n";
    f << "triggerbot=" << g_cfg->triggerbot.load() << "\n";
    f << "bhop=" << g_cfg->bhop.load() << "\n";
    f << "aimFov=" << g_cfg->aimFov.load() << "\n";
    f << "aimSmooth=" << g_cfg->aimSmooth.load() << "\n";
    f << "aimBone=" << g_cfg->aimBone.load() << "\n";
    f << "targetMode=" << g_cfg->targetMode.load() << "\n";
    f << "espColor=" << g_cfg->espColor[0] << "," << g_cfg->espColor[1] << ","
      << g_cfg->espColor[2] << "," << g_cfg->espColor[3] << "\n";
    f << "visibleColor=" << g_cfg->visibleColor[0] << "," << g_cfg->visibleColor[1] << ","
      << g_cfg->visibleColor[2] << "," << g_cfg->visibleColor[3] << "\n";
    return true;
}

inline bool LoadProfile(const std::string& name) {
    if (!g_cfg) return false;
    std::string path = std::string(CONFIG_DIR) + "/" + name + ".cfg";
    std::ifstream f(path);
    if (!f) return false;

    std::string line;
    while (std::getline(f, line)) {
        auto eq = line.find('=');
        if (eq == std::string::npos) continue;
        std::string key = line.substr(0, eq);
        std::string val = line.substr(eq + 1);

        auto toBool = [](const std::string& v) { return v == "1" || v == "true"; };

        if (key == "espEnabled") g_cfg->espEnabled = toBool(val);
        else if (key == "boxEsp") g_cfg->boxEsp = toBool(val);
        else if (key == "skeletonEsp") g_cfg->skeletonEsp = toBool(val);
        else if (key == "snaplines") g_cfg->snaplines = toBool(val);
        else if (key == "healthBar") g_cfg->healthBar = toBool(val);
        else if (key == "nameTags") g_cfg->nameTags = toBool(val);
        else if (key == "distanceEsp") g_cfg->distanceEsp = toBool(val);
        else if (key == "radarHack") g_cfg->radarHack = toBool(val);
        else if (key == "antiFlash") g_cfg->antiFlash = toBool(val);
        else if (key == "silentAim") g_cfg->silentAim = toBool(val);
        else if (key == "aimVisibleOnly") g_cfg->aimVisibleOnly = toBool(val);
        else if (key == "rcs") g_cfg->rcs = toBool(val);
        else if (key == "triggerbot") g_cfg->triggerbot = toBool(val);
        else if (key == "bhop") g_cfg->bhop = toBool(val);
        else if (key == "aimFov") g_cfg->aimFov = std::stof(val);
        else if (key == "aimSmooth") g_cfg->aimSmooth = std::stof(val);
        else if (key == "aimBone") g_cfg->aimBone = std::stoi(val);
        else if (key == "targetMode") g_cfg->targetMode = std::stoi(val);
        else if (key == "espColor") {
            sscanf(val.c_str(), "%f,%f,%f,%f",
                   &g_cfg->espColor[0], &g_cfg->espColor[1],
                   &g_cfg->espColor[2], &g_cfg->espColor[3]);
        }
        else if (key == "visibleColor") {
            sscanf(val.c_str(), "%f,%f,%f,%f",
                   &g_cfg->visibleColor[0], &g_cfg->visibleColor[1],
                   &g_cfg->visibleColor[2], &g_cfg->visibleColor[3]);
        }
    }
    return true;
}

inline std::vector<std::string> ListProfiles() {
    EnsureDir();
    std::vector<std::string> list;
    for (auto& p : std::filesystem::directory_iterator(CONFIG_DIR)) {
        if (p.path().extension() == ".cfg")
            list.push_back(p.path().stem().string());
    }
    return list;
}

} // namespace config
