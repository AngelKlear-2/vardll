#include "offsets.hpp"
#include <fstream>
#include <sstream>
#include <iostream>

// ultra light key:value parser (no json lib needed)
static uintptr_t GetHex(const std::string& line) {
    size_t p = line.find(':');
    if (p == std::string::npos) return 0;
    std::string v = line.substr(p + 1);
    while (!v.empty() && (v.front() == ' ' || v.front() == '"')) v.erase(0, 1);
    while (!v.empty() && (v.back() == ',' || v.back() == '"' || v.back() == ' ')) v.pop_back();
    return std::stoull(v, nullptr, 0);
}

bool Offsets::Load(const std::string& path) {
    std::ifstream f(path);
    if (!f) return false;
    std::string line;
    while (std::getline(f, line)) {
        if (line.find("dwClientState") != std::string::npos)            dwClientState = GetHex(line);
        else if (line.find("dwLocalPlayer") != std::string::npos)       dwLocalPlayer = GetHex(line);
        else if (line.find("dwEntityList") != std::string::npos)        dwEntityList = GetHex(line);
        else if (line.find("dwGlowObjectManager") != std::string::npos) dwGlowObjectManager = GetHex(line);
        else if (line.find("dwViewMatrix") != std::string::npos)        dwViewMatrix = GetHex(line);
        else if (line.find("dwClientState_ViewAngles") != std::string::npos) dwClientState_ViewAngles = GetHex(line);
        else if (line.find("m_iHealth") != std::string::npos)           m_iHealth = GetHex(line);
        else if (line.find("m_iTeamNum") != std::string::npos)          m_iTeamNum = GetHex(line);
        else if (line.find("m_vecOrigin") != std::string::npos)         m_vecOrigin = GetHex(line);
        else if (line.find("m_dwBoneMatrix") != std::string::npos)      m_dwBoneMatrix = GetHex(line);
        else if (line.find("m_bDormant") != std::string::npos)          m_bDormant = GetHex(line);
        else if (line.find("m_iGlowIndex") != std::string::npos)        m_iGlowIndex = GetHex(line);
        else if (line.find("m_flFlashDuration") != std::string::npos)   m_flFlashDuration = GetHex(line);
        else if (line.find("m_aimPunchAngle") != std::string::npos)     m_aimPunchAngle = GetHex(line);
        else if (line.find("m_fFlags") != std::string::npos)            m_fFlags = GetHex(line);
        else if (line.find("m_bSpotted") != std::string::npos)          m_bSpotted = GetHex(line);
        else if (line.find("m_iCrosshairId") != std::string::npos)      m_iCrosshairId = GetHex(line);
    }
    return dwLocalPlayer != 0 && dwEntityList != 0;
}

bool Offsets::Save(const std::string& path) const {
    std::ofstream f(path);
    if (!f) return false;
    f << "{\n";
    f << "  \"dwClientState\": " << dwClientState << ",\n";
    f << "  \"dwLocalPlayer\": " << dwLocalPlayer << ",\n";
    f << "  \"dwEntityList\": " << dwEntityList << ",\n";
    f << "  \"dwGlowObjectManager\": " << dwGlowObjectManager << ",\n";
    f << "  \"dwViewMatrix\": " << dwViewMatrix << ",\n";
    f << "  \"dwClientState_ViewAngles\": " << dwClientState_ViewAngles << ",\n";
    f << "  \"m_iHealth\": " << m_iHealth << ",\n";
    f << "  \"m_iTeamNum\": " << m_iTeamNum << ",\n";
    f << "  \"m_vecOrigin\": " << m_vecOrigin << ",\n";
    f << "  \"m_dwBoneMatrix\": " << m_dwBoneMatrix << ",\n";
    f << "  \"m_bDormant\": " << m_bDormant << ",\n";
    f << "  \"m_iGlowIndex\": " << m_iGlowIndex << ",\n";
    f << "  \"m_flFlashDuration\": " << m_flFlashDuration << ",\n";
    f << "  \"m_aimPunchAngle\": " << m_aimPunchAngle << ",\n";
    f << "  \"m_fFlags\": " << m_fFlags << ",\n";
    f << "  \"m_bSpotted\": " << m_bSpotted << ",\n";
    f << "  \"m_iCrosshairId\": " << m_iCrosshairId << "\n";
    f << "}\n";
    return true;
}
