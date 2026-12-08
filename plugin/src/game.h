// game.h - access to the running game (GTA VI Xbox build 1.0.2.1)
//
// The emulator maps game_scarlett_master.exe as a DLL with a generated name, so the image base
// is found by scanning loaded modules for known bytes at known RVAs. Every address below is an
// RVA (offset from that base) and is only valid for build 1.0.2.1.
#pragma once

#include <cstddef>
#include <cstdint>

#include "vise.h"

namespace hwga::game {

namespace rva {
// Resolves a 16-byte script handle to the CVehicle/CEntity object: void* fn(const void* handle16).
constexpr uintptr_t kHandleToEntity = 0x0d35050;
// Vehicle components are looked up by the u32 at vehicle+0x9c: uintptr_t fn(uint32_t index).
constexpr uintptr_t kTransmission = 0x5056860;  // -> T, gearbox at T+0x10
constexpr uintptr_t kWheels = 0x515d910;        // -> W, wheel count +0x94, CWheel* array +0x98
// Picture lookup by 64-bit asset key (used by phone avatars, app icons, ...).
constexpr uintptr_t kAssetPicture = 0x4037a10;
// Wraps a texture for the UI: void* fn(heap, tex, 0, kind, slot, key, place16*).
constexpr uintptr_t kWrapTexture = 0x4036f20;
// Texture description and creation, the same recipe the game uses for its 1x1 default textures.
constexpr uintptr_t kTextureDesc = 0x501f4a0;
constexpr uintptr_t kTextureCreate = 0x5204e60;
}  // namespace rva

namespace offs {
constexpr size_t kVehicleComponentIndex = 0x9c;
constexpr size_t kWheelCount = 0x94;
constexpr size_t kWheelArray = 0x98;
constexpr size_t kWheelSpin = 0x14;  // float rad/s, followed by the previous frame's value at +0x18
}  // namespace offs

// Finds the game image. Returns false when the build does not match.
bool init(const vise_host_api_v1* host);
uintptr_t base();

// True when [p, p+n) is committed, readable memory. Used before every raw read.
bool readable(uintptr_t p, size_t n);

// Calls a native by its 64-bit hash through the VISE host. Arguments and returns are 8-byte cells.
bool call_native(uint64_t hash, vise_native_ctx_v1& ctx);

// The vehicle the player is using, as raw object pointer, plus its speed in m/s.
// Returns 0 when the player is on foot. Must run on the script thread (VISE tick).
uintptr_t player_vehicle(float* speed_out);

template <typename Fn>
Fn at(uintptr_t rva_value) {
    return reinterpret_cast<Fn>(base() + rva_value);
}

}  // namespace hwga::game
