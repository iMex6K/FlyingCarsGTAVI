// image.h - loading the contact picture
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace hwga {

struct Image {
    int width = 0;
    int height = 0;
    std::vector<uint8_t> rgba;  // rows top-down, 4 bytes per pixel
};

// Loads a PNG or JPEG, crops it to a centred square, scales it to size x size and cuts it to a
// circle with a soft edge (the phone draws avatars as they are, round ones have clear corners).
bool load_round_avatar(const std::wstring& path, int size, Image* out);

}  // namespace hwga
