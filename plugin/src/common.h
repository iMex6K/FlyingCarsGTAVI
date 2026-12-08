// common.h - shared includes, paths and logging for HereWeGoAgain.asi
#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <cstdint>
#include <string>

namespace hwga {

// Folders and files the plugin uses. Filled once in plugin_init (main.cpp).
struct Paths {
    std::wstring data_dir;   // bin\plugins\HereWeGoAgain\        (ini, sounds, picture, log)
    std::wstring ini;        // bin\plugins\HereWeGoAgain\HereWeGoAgain.ini
    std::wstring log;        // bin\plugins\HereWeGoAgain\HereWeGoAgain.log
    std::wstring storage;    // bin\scripts\.data\HereWeGoAgain.json  (written by the Luau script)
};
extern Paths g_paths;

// Appends one time-stamped line to HereWeGoAgain.log (printf style).
void log(const char* fmt, ...);

// Reads an integer from the [settings] section of HereWeGoAgain.ini.
int ini_int(const wchar_t* key, int fallback);

bool file_exists(const std::wstring& path);

}  // namespace hwga
