// detour.cpp - see detour.h
#include "detour.h"

#include "common.h"
#include "game.h"

#include <cstring>

namespace hwga {

namespace {

constexpr size_t kJumpSize = 14;  // FF 25 00000000 <abs64>: jmp qword ptr [rip+0]

void write_jump(uint8_t* at, const void* destination) {
    at[0] = 0xFF;
    at[1] = 0x25;
    std::memset(at + 2, 0, 4);
    const uint64_t dest = reinterpret_cast<uint64_t>(destination);
    std::memcpy(at + 6, &dest, sizeof dest);
}

}  // namespace

void* install_detour(void* target, void* hook, const uint8_t* expected, size_t length) {
    auto* site = static_cast<uint8_t*>(target);
    if (length < kJumpSize || !game::readable(reinterpret_cast<uintptr_t>(site), length) ||
        std::memcmp(site, expected, length) != 0) {
        return nullptr;
    }

    // Trampoline: the original bytes, then a jump back behind them.
    auto* tramp = static_cast<uint8_t*>(
        VirtualAlloc(nullptr, length + kJumpSize, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!tramp) return nullptr;
    std::memcpy(tramp, site, length);
    write_jump(tramp + length, site + length);

    DWORD old = 0;
    if (!VirtualProtect(site, length, PAGE_EXECUTE_READWRITE, &old)) {
        VirtualFree(tramp, 0, MEM_RELEASE);
        return nullptr;
    }
    uint8_t patch[32];
    write_jump(patch, hook);
    std::memset(patch + kJumpSize, 0x90, length - kJumpSize);  // pad the rest of the last instruction
    std::memcpy(site, patch, length);
    VirtualProtect(site, length, old, &old);
    FlushInstructionCache(GetCurrentProcess(), site, length);
    return tramp;
}

}  // namespace hwga
