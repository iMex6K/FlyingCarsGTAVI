// message.cpp - see message.h
#include "message.h"

#include "common.h"

#include <utility>

namespace hwga::message {

namespace {

constexpr UINT kShowMessage = WM_APP + 1;  // wParam = milliseconds, lParam = new[] wchar_t text
constexpr COLORREF kBackground = RGB(12, 12, 16);
constexpr COLORREF kAccent = RGB(240, 200, 60);
constexpr BYTE kOpacity = 210;

HANDLE g_thread = nullptr;
DWORD g_thread_id = 0;
HWND g_window = nullptr;
HFONT g_font = nullptr;
std::wstring g_text;

const wchar_t* text_for(const std::string& id) {
    const bool german = PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_GERMAN;
    if (id == "cheat_on") return german ? L"Cheat aktiviert" : L"Cheat activated";
    if (id == "cheat_off") return german ? L"Cheat deaktiviert" : L"Cheat deactivated";
    return nullptr;
}

// The largest visible window of this process is the game window.
BOOL CALLBACK find_game_window(HWND h, LPARAM lp) {
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    if (pid != GetCurrentProcessId() || h == g_window || !IsWindowVisible(h)) return TRUE;
    RECT r;
    GetWindowRect(h, &r);
    auto* best = reinterpret_cast<std::pair<HWND, long>*>(lp);
    const long area = (r.right - r.left) * (r.bottom - r.top);
    if (area > best->second) *best = {h, area};
    return TRUE;
}

LRESULT CALLBACK window_proc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(h, &ps);
            RECT r;
            GetClientRect(h, &r);
            HBRUSH bg = CreateSolidBrush(kBackground);
            FillRect(dc, &r, bg);
            DeleteObject(bg);
            RECT bar = r;
            bar.right = bar.left + 4;
            HBRUSH accent = CreateSolidBrush(kAccent);
            FillRect(dc, &bar, accent);
            DeleteObject(accent);
            SetBkMode(dc, TRANSPARENT);
            SetTextColor(dc, kAccent);
            HGDIOBJ old = SelectObject(dc, g_font);
            RECT t = r;
            t.left += 16;
            DrawTextW(dc, g_text.c_str(), -1, &t, DT_SINGLELINE | DT_VCENTER | DT_LEFT);
            SelectObject(dc, old);
            EndPaint(h, &ps);
            return 0;
        }
        case WM_TIMER:
            KillTimer(h, 1);
            ShowWindow(h, SW_HIDE);
            return 0;
        case WM_NCHITTEST:
            return HTTRANSPARENT;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

void place_and_show(int milliseconds) {
    std::pair<HWND, long> game{nullptr, 0};
    EnumWindows(find_game_window, reinterpret_cast<LPARAM>(&game));
    RECT area{0, 0, 800, 600};
    if (game.first) {
        GetClientRect(game.first, &area);
        MapWindowPoints(game.first, nullptr, reinterpret_cast<POINT*>(&area), 2);
    }

    HDC dc = GetDC(g_window);
    HGDIOBJ old = SelectObject(dc, g_font);
    SIZE text{};
    GetTextExtentPoint32W(dc, g_text.c_str(), static_cast<int>(g_text.size()), &text);
    SelectObject(dc, old);
    ReleaseDC(g_window, dc);

    const int x = area.left + (area.right - area.left) / 40;
    const int y = area.top + (area.bottom - area.top) / 12;
    SetWindowPos(g_window, HWND_TOPMOST, x, y, text.cx + 34, text.cy + 16, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    InvalidateRect(g_window, nullptr, TRUE);
    SetTimer(g_window, 1, static_cast<UINT>(milliseconds), nullptr);
}

DWORD WINAPI ui_thread(void*) {
    HINSTANCE instance = GetModuleHandleW(nullptr);
    WNDCLASSW wc{};
    wc.lpfnWndProc = window_proc;
    wc.hInstance = instance;
    wc.lpszClassName = L"HereWeGoAgainMessage";
    RegisterClassW(&wc);
    g_window = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                               wc.lpszClassName, L"", WS_POPUP, 0, 0, 10, 10, nullptr, nullptr, instance, nullptr);
    SetLayeredWindowAttributes(g_window, 0, kOpacity, LWA_ALPHA);
    g_font = CreateFontW(-22, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == kShowMessage) {
            wchar_t* text = reinterpret_cast<wchar_t*>(msg.lParam);
            g_text = text;
            delete[] text;
            place_and_show(static_cast<int>(msg.wParam));
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    DestroyWindow(g_window);
    DeleteObject(g_font);
    return 0;
}

}  // namespace

void start() { g_thread = CreateThread(nullptr, 0, ui_thread, nullptr, 0, &g_thread_id); }

void stop() {
    if (g_thread_id) PostThreadMessageW(g_thread_id, WM_QUIT, 0, 0);
    if (g_thread) {
        WaitForSingleObject(g_thread, 1000);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
}

void show(const std::string& id, int milliseconds) {
    const wchar_t* text = text_for(id);
    if (!text || !g_thread_id) return;
    const size_t n = wcslen(text) + 1;
    auto* copy = new wchar_t[n];
    wcscpy(copy, text);
    if (!PostThreadMessageW(g_thread_id, kShowMessage, static_cast<WPARAM>(milliseconds), reinterpret_cast<LPARAM>(copy)))
        delete[] copy;
}

}  // namespace hwga::message
