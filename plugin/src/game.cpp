// game.cpp - locating the game image and small helpers around it
#include "game.h"

#include "common.h"

#include <tlhelp32.h>

#include <cstring>

namespace hwga::game {

namespace {

const vise_host_api_v1* g_host = nullptr;
uintptr_t g_base = 0;

// First 16 bytes of three functions this plugin relies on. If all three match, it is build 1.0.2.1.
struct Signature {
    uintptr_t rva;
    uint8_t bytes[16];
};
const Signature kSignatures[] = {
    {rva::kHandleToEntity, {0x56, 0x48, 0x83, 0xec, 0x20, 0xe8, 0x76, 0x22, 0x70, 0xff, 0x48, 0x85, 0xc0, 0x74, 0x1e, 0x48}},
    {rva::kTransmission, {0x89, 0xc8, 0x25, 0x00, 0x00, 0x3e, 0x00, 0x3d, 0x00, 0x00, 0x04, 0x00, 0x75, 0x3a, 0x81, 0xe1}},
    {rva::kWrapTexture, {0x41, 0x57, 0x41, 0x56, 0x41, 0x54, 0x56, 0x57, 0x55, 0x53, 0x48, 0x83, 0xec, 0x60, 0xc5, 0xf8}},
};

// Native hashes (build 1.0.2.1).
constexpr uint64_t kGetPlayerPed = 0x2DFE46C8D8A0DAA1ull;          // PLAYER::GET_PLAYER_PED(i32) -> h
constexpr uint64_t kGetVehiclePedIsUsing = 0xE5D157829F6B52FEull;  // PED::GET_VEHICLE_PED_IS_USING(h, b) -> h
constexpr uint64_t kGetEntitySpeed = 0x5ACC207E04945AEFull;        // ENTITY::GET_ENTITY_SPEED(h) -> f32

bool matches(uintptr_t module_base, const Signature& sig) {
    uintptr_t p = module_base + sig.rva;
    return readable(p, sizeof sig.bytes) && std::memcmp(reinterpret_cast<void*>(p), sig.bytes, sizeof sig.bytes) == 0;
}

uintptr_t find_image() {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, GetCurrentProcessId());
    if (snap == INVALID_HANDLE_VALUE) return 0;
    uintptr_t found = 0;
    MODULEENTRY32W me{};
    me.dwSize = sizeof me;
    for (BOOL ok = Module32FirstW(snap, &me); ok && !found; ok = Module32NextW(snap, &me)) {
        uintptr_t b = reinterpret_cast<uintptr_t>(me.modBaseAddr);
        if (me.modBaseSize < 0x5300000) continue;
        bool all = true;
        for (const Signature& s : kSignatures) all = all && matches(b, s);
        if (all) found = b;
    }
    CloseHandle(snap);
    return found;
}

}  // namespace

bool init(const vise_host_api_v1* host) {
    g_host = host;
    g_base = find_image();
    return g_base != 0;
}

uintptr_t base() { return g_base; }

bool readable(uintptr_t p, size_t n) {
    MEMORY_BASIC_INFORMATION mbi;
    if (!p || !VirtualQuery(reinterpret_cast<void*>(p), &mbi, sizeof mbi)) return false;
    if (mbi.State != MEM_COMMIT || (mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD))) return false;
    return p + n <= reinterpret_cast<uintptr_t>(mbi.BaseAddress) + mbi.RegionSize;
}

bool call_native(uint64_t hash, vise_native_ctx_v1& ctx) {
    ctx.size = sizeof ctx;
    ctx.flags = 0;
    ctx.return_count = 0;
    return g_host && g_host->invoke_native && g_host->invoke_native(g_host->ctx, hash, &ctx) == VISE_OK;
}

uintptr_t player_vehicle(float* speed_out) {
    vise_native_ctx_v1 ped{};
    ped.arg_count = 1;
    ped.args[0] = 0;
    if (!call_native(kGetPlayerPed, ped) || ped.return_count < 2) return 0;

    vise_native_ctx_v1 veh{};
    veh.arg_count = 3;
    veh.args[0] = ped.returns[0];
    veh.args[1] = ped.returns[1];
    veh.args[2] = 0;
    if (!call_native(kGetVehiclePedIsUsing, veh) || veh.return_count < 2 || veh.returns[0] == 0) return 0;

    vise_native_ctx_v1 spd{};
    spd.arg_count = 2;
    spd.args[0] = veh.returns[0];
    spd.args[1] = veh.returns[1];
    float speed = 0.0f;
    if (call_native(kGetEntitySpeed, spd) && spd.return_count >= 1) std::memcpy(&speed, &spd.returns[0], sizeof speed);
    if (speed_out) *speed_out = speed;

    uint64_t handle[2] = {veh.returns[0], veh.returns[1]};
    auto to_entity = at<void* (*)(const void*)>(rva::kHandleToEntity);
    return reinterpret_cast<uintptr_t>(to_entity(handle));
}

}  // namespace hwga::game
