// main.cpp - HereWeGoAgain.asi, the native half of the "flying cars" mod (VISE plugin)
//
//   * plays the flight song and the activation sound           (audio.cpp)
//   * shows the small "cheat activated" message                (message.cpp)
//   * keeps the engine sounding normal while the car flies     (engine_sound.cpp)
//   * shows your picture for the "Carl Johnson" phone contact  (contact_picture.cpp)
//
// It follows the Luau script HereWeGoAgain.luau through the vise.storage file (storage_link.cpp).
#include "common.h"

#include "audio.h"
#include "contact_picture.h"
#include "engine_sound.h"
#include "game.h"
#include "message.h"
#include "storage_link.h"
#include "vise.h"

#include <atomic>

namespace hwga {

namespace {

constexpr char kName[] = "HereWeGoAgain";
constexpr char kVersion[] = "1.0.0";
constexpr char kAuthor[] = "iMex6K";
constexpr DWORD kPollMs = 15;

std::atomic<bool> g_stop{false};
HANDLE g_worker = nullptr;

struct AudioSettings {
    float music_volume;
    int fade_in_ms;
    int fade_out_ms;
    bool loop;
    float sfx_volume;
    int message_ms;

    static AudioSettings load() {
        return {ini_int(L"music_volume", 350) / 1000.0f, ini_int(L"fade_in_ms", 4000), ini_int(L"fade_out_ms", 1200),
                ini_int(L"music_loop", 1) != 0,          ini_int(L"sfx_volume", 1000) / 1000.0f,
                ini_int(L"message_ms", 2500)};
    }
};

// Follows the script state and drives music, activation sound and messages.
DWORD WINAPI worker(void*) {
    Pcm music, activation;
    Voice music_voice, sfx_voice;
    bool first = true, music_wanted = false;
    long last_sfx = 0, last_toast = 0;

    while (!g_stop.load()) {
        ScriptState state;
        if (poll_script_state(&state)) {
            const AudioSettings cfg = AudioSettings::load();
            engine_sound::set_flying(state.flying);

            if (first) {  // do not replay what happened before the game started
                last_sfx = state.sfx_seq;
                last_toast = state.toast_seq;
                first = false;
            }
            if (state.toast_seq != last_toast) {
                last_toast = state.toast_seq;
                message::show(state.toast, cfg.message_ms);
            }
            if (state.sfx_seq != last_sfx) {
                last_sfx = state.sfx_seq;
                if (!activation.ok) activation = decode_mp3(g_paths.data_dir + L"activate.mp3");
                if (activation.ok) sfx_voice.start(&activation, false, cfg.sfx_volume);
            }
            if (state.music_on != music_wanted) {
                music_wanted = state.music_on;
                if (music_wanted) {
                    if (!music.ok) {
                        music = decode_mp3(g_paths.data_dir + L"music.mp3");
                        if (!music.ok) log("music.mp3 missing or not readable");
                    }
                    if (music.ok) {
                        if (!music_voice.active()) music_voice.start(&music, cfg.loop, 0.0f);
                        music_voice.fade_to(cfg.music_volume, cfg.fade_in_ms);
                    }
                } else if (music_voice.active()) {
                    music_voice.fade_to(0.0f, cfg.fade_out_ms);
                }
            }
        }

        music_voice.pump();
        if (music_voice.active() && !music_wanted && music_voice.gain() <= 0.0f) music_voice.stop();
        sfx_voice.pump();
        Sleep(kPollMs);
    }
    return 0;
}

void VISE_CALL on_tick(void*, double) { engine_sound::tick(); }

std::wstring module_dir() {
    HMODULE self = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&module_dir), &self);
    wchar_t path[MAX_PATH];
    GetModuleFileNameW(self, path, MAX_PATH);
    std::wstring s(path);
    return s.substr(0, s.find_last_of(L"\\/") + 1);
}

}  // namespace

}  // namespace hwga

using namespace hwga;

VISE_PLUGIN_ENTRY(const vise_host_api_v1* host, vise_plugin_info_v1* info) {
    if (info) {
        info->size = sizeof(*info);
        info->abi_major = VISE_ABI_MAJOR;
        info->abi_minor = VISE_ABI_MINOR;
        info->name = {kName, sizeof(kName) - 1};
        info->version = {kVersion, sizeof(kVersion) - 1};
        info->author = {kAuthor, sizeof(kAuthor) - 1};
    }

    // bin\plugins\HereWeGoAgain.asi -> bin\plugins\HereWeGoAgain\ and bin\scripts\.data\HereWeGoAgain.json
    const std::wstring plugins = module_dir();
    const std::wstring bin = plugins.substr(0, plugins.find_last_of(L"\\/", plugins.size() - 2) + 1);
    g_paths.data_dir = plugins + L"HereWeGoAgain\\";
    g_paths.ini = g_paths.data_dir + L"HereWeGoAgain.ini";
    g_paths.log = g_paths.data_dir + L"HereWeGoAgain.log";
    g_paths.storage = bin + L"scripts\\.data\\HereWeGoAgain.json";
    CreateDirectoryW(g_paths.data_dir.c_str(), nullptr);
    log("HereWeGoAgain %s loaded", kVersion);

    if (game::init(host)) {
        engine_sound::set_enabled(ini_int(L"engine_sound_fix", 1) != 0);
        if (host->register_tick && host->size >= sizeof(vise_host_api_v1)) {
            vise_handle_t tick{};
            host->register_tick(host->ctx, on_tick, nullptr, &tick);
        }
        if (ini_int(L"contact_picture", 1) != 0) contact_picture::install();
    } else {
        log("game build not recognised (expected 1.0.2.1): engine sound fix and contact picture are off");
    }

    message::start();
    g_stop = false;
    g_worker = CreateThread(nullptr, 0, worker, nullptr, 0, nullptr);
    return VISE_OK;
}

VISE_PLUGIN_SHUTDOWN(const vise_host_api_v1*) {
    g_stop = true;
    if (g_worker) {
        WaitForSingleObject(g_worker, 2000);
        CloseHandle(g_worker);
        g_worker = nullptr;
    }
    message::stop();
}
