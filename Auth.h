#pragma once
#include <cstdint>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>
#include "PlatformIO.h"

// Egyszerű, determinisztikus jelszó-hash (FNV-1a 64 bit, fix sóval).
// Nem kriptográfiailag erős, kizárólag játékos/offline belépéshez való.
inline std::string HashPassword(const std::string& password) {
    const std::string salted = "SL-SYSTEM::" + password + "::SHADOW";
    uint64_t h = 14695981039346656037ULL;
    for (unsigned char c : salted) {
        h ^= (uint64_t)c;
        h *= 1099511628211ULL;
    }
    std::ostringstream out;
    out << std::hex << std::setw(16) << std::setfill('0') << h;
    return out.str();
}

inline bool IsValidUsername(const std::string& name) {
    if (name.size() < 3 || name.size() > 24) return false;
    for (unsigned char c : name) {
        bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                  (c >= '0' && c <= '9') || c == '_' || c == '-' || c == '.';
        if (!ok) return false;
    }
    return true;
}

struct UserStore {
    std::vector<std::pair<std::string, std::string>> users; // név, jelszó-hash

    bool Empty() const { return users.empty(); }

    bool Load(const std::string& filename) {
        users.clear();
        std::string data = ReadTextFile(filename);
        if (data.empty()) return false;
        std::istringstream in(data);
        std::string line;
        while (std::getline(in, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;
            size_t pos = line.find('\t');
            if (pos == std::string::npos) continue;
            std::string name = line.substr(0, pos);
            std::string hash = line.substr(pos + 1);
            if (!name.empty() && !hash.empty()) {
                users.push_back({name, hash});
            }
        }
        return !users.empty();
    }

    bool Save(const std::string& filename) const {
        std::ostringstream out;
        for (const auto& u : users) {
            out << u.first << '\t' << u.second << '\n';
        }
        return WriteTextFile(filename, out.str());
    }

    bool Exists(const std::string& name) const {
        for (const auto& u : users) {
            if (u.first == name) return true;
        }
        return false;
    }

    bool Authenticate(const std::string& name, const std::string& password) const {
        std::string hash = HashPassword(password);
        for (const auto& u : users) {
            if (u.first == name && u.second == hash) return true;
        }
        return false;
    }

    bool Register(const std::string& name, const std::string& password) {
        if (!IsValidUsername(name) || password.size() < 4 || password.size() > 64) return false;
        if (Exists(name)) return false;
        users.push_back({name, HashPassword(password)});
        return true;
    }
};
