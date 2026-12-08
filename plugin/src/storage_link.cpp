// storage_link.cpp - see storage_link.h. The JSON is small and flat, so a tiny reader suffices.
#include "storage_link.h"

#include "common.h"

#include <cstdlib>
#include <cstring>

namespace hwga {

namespace {

FILETIME g_last_write{};

// Points behind `"key":` (whitespace skipped), or nullptr.
const char* find_value(const char* json, const char* key) {
    char quoted[64];
    snprintf(quoted, sizeof quoted, "\"%s\"", key);
    const char* p = strstr(json, quoted);
    if (!p) return nullptr;
    p = strchr(p + strlen(quoted), ':');
    if (!p) return nullptr;
    ++p;
    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') ++p;
    return p;
}

bool read_bool(const char* json, const char* key) {
    const char* v = find_value(json, key);
    return v && strncmp(v, "true", 4) == 0;
}

long read_long(const char* json, const char* key) {
    const char* v = find_value(json, key);
    return v ? strtol(v, nullptr, 10) : 0;
}

std::string read_string(const char* json, const char* key) {
    std::string s;
    const char* v = find_value(json, key);
    if (!v || *v != '"') return s;
    for (++v; *v && *v != '"' && s.size() < 64; ++v) {
        if (*v == '\\' && v[1]) ++v;
        s.push_back(*v);
    }
    return s;
}

}  // namespace

bool poll_script_state(ScriptState* out) {
    WIN32_FILE_ATTRIBUTE_DATA fa;
    if (!GetFileAttributesExW(g_paths.storage.c_str(), GetFileExInfoStandard, &fa)) return false;
    if (CompareFileTime(&fa.ftLastWriteTime, &g_last_write) == 0) return false;

    HANDLE h = CreateFileW(g_paths.storage.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                           nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    static char json[64 * 1024];
    DWORD n = 0;
    const BOOL ok = ReadFile(h, json, sizeof json - 1, &n, nullptr);
    CloseHandle(h);
    if (!ok) return false;
    json[n] = 0;
    g_last_write = fa.ftLastWriteTime;

    out->flying = read_bool(json, "flying");
    out->music_on = read_bool(json, "music_on");
    out->sfx_seq = read_long(json, "sfx_seq");
    out->toast_seq = read_long(json, "toast_seq");
    out->toast = read_string(json, "toast");
    return true;
}

}  // namespace hwga
