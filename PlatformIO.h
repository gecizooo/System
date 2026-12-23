#pragma once
#include "raylib.h"
#include <string>

// Fájlolvasás/írás a raylib fájlkezelőjén keresztül.
// Androidon ez a __wrap_fopen miatt az APK assetjeiből olvas,
// íráskor pedig az alkalmazás belső tárhelyére (internalDataPath) ment.
inline std::string ReadTextFile(const std::string& fileName) {
    char* text = LoadFileText(fileName.c_str());
    if (!text) return {};
    std::string result(text);
    UnloadFileText(text);
    return result;
}

inline bool WriteTextFile(const std::string& fileName, const std::string& content) {
    return SaveFileText(fileName.c_str(), const_cast<char*>(content.c_str()));
}
