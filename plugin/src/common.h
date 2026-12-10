// common.h - shared includes, paths and logging for FlyingCars.asi
#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <cstdint>
#include <string>

namespace hwga {

// Folders and files the plugin uses. Filled once in plugin_init (main.cpp).
struct Paths {
    std::wstring data_dir;   // bin\plugins\FlyingCars\        (ini, sounds, picture, log)
    std::wstring ini;        // bin\plugins\FlyingCars\FlyingCars.ini
    std::wstring log;        // bin\plugins\FlyingCars\FlyingCars.log
    std::wstring storage;    // bin\scripts\.data\FlyingCars.json  (written by the Luau script)
};
extern Paths g_paths;

// Appends one time-stamped line to FlyingCars.log (printf style).
void log(const char* fmt, ...);

// Reads an integer from the [settings] section of FlyingCars.ini.
int ini_int(const wchar_t* key, int fallback);

bool file_exists(const std::wstring& path);

}  // namespace hwga
