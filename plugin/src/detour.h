// detour.h - minimal function hook for x64 (absolute jump, no external library)
#pragma once

#include <cstddef>
#include <cstdint>

namespace hwga {

// Replaces the start of `target` with a jump to `hook` and returns a trampoline that runs the
// original code. `expected` must hold the exact bytes at `target`; they are also the bytes that get
// relocated, so they must end on an instruction boundary, be at least 14 bytes long and contain no
// RIP-relative instructions. Returns nullptr (and changes nothing) when the bytes differ.
void* install_detour(void* target, void* hook, const uint8_t* expected, size_t length);

}  // namespace hwga
