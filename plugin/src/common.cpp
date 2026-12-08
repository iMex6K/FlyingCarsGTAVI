// common.cpp - logging and ini access
#include "common.h"

#include <cstdarg>
#include <cstdio>

namespace hwga {

Paths g_paths;

void log(const char* fmt, ...) {
    FILE* f = _wfopen(g_paths.log.c_str(), L"a");
    if (!f) return;
    SYSTEMTIME st;
    GetLocalTime(&st);
    fprintf(f, "[%02d:%02d:%02d] ", st.wHour, st.wMinute, st.wSecond);
    va_list ap;
    va_start(ap, fmt);
    vfprintf(f, fmt, ap);
    va_end(ap);
    fputc('\n', f);
    fclose(f);
}

int ini_int(const wchar_t* key, int fallback) {
    return (int)GetPrivateProfileIntW(L"settings", key, fallback, g_paths.ini.c_str());
}

bool file_exists(const std::wstring& path) {
    DWORD a = GetFileAttributesW(path.c_str());
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}

}  // namespace hwga
