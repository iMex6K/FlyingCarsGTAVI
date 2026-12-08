// image.cpp - see image.h. Decoding by stb_image (public domain / MIT).
#include "image.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

#define STBI_ONLY_PNG
#define STBI_ONLY_JPEG
#define STBI_NO_STDIO
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

namespace hwga {

namespace {

bool read_file(const std::wstring& path, std::vector<uint8_t>* out) {
    FILE* f = _wfopen(path.c_str(), L"rb");
    if (!f) return false;
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (size <= 0 || size > 32 * 1024 * 1024) {
        fclose(f);
        return false;
    }
    out->resize(size);
    const bool ok = fread(out->data(), 1, size, f) == static_cast<size_t>(size);
    fclose(f);
    return ok;
}

}  // namespace

bool load_round_avatar(const std::wstring& path, int size, Image* out) {
    std::vector<uint8_t> file;
    if (!read_file(path, &file)) return false;

    int w = 0, h = 0, channels = 0;
    stbi_uc* src = stbi_load_from_memory(file.data(), static_cast<int>(file.size()), &w, &h, &channels, 4);
    if (!src) return false;

    // Centred square crop, then box-filtered downscale (or nearest upscale for small pictures).
    const int side = w < h ? w : h;
    const int x0 = (w - side) / 2, y0 = (h - side) / 2;
    const double scale = static_cast<double>(side) / size;
    const double centre = (size - 1) / 2.0, radius = size / 2.0;

    out->width = out->height = size;
    out->rgba.assign(static_cast<size_t>(size) * size * 4, 0);
    for (int y = 0; y < size; ++y) {
        for (int x = 0; x < size; ++x) {
            const int sx0 = x0 + static_cast<int>(x * scale), sy0 = y0 + static_cast<int>(y * scale);
            const int sx1 = std::max(sx0 + 1, x0 + static_cast<int>((x + 1) * scale));
            const int sy1 = std::max(sy0 + 1, y0 + static_cast<int>((y + 1) * scale));
            double acc[4] = {0, 0, 0, 0};
            int n = 0;
            for (int sy = sy0; sy < sy1 && sy < h; ++sy) {
                for (int sx = sx0; sx < sx1 && sx < w; ++sx) {
                    const stbi_uc* p = src + (static_cast<size_t>(sy) * w + sx) * 4;
                    for (int c = 0; c < 4; ++c) acc[c] += p[c];
                    ++n;
                }
            }
            // Circle mask with a one-pixel soft edge.
            const double d = std::hypot(x - centre, y - centre);
            const double cover = std::min(1.0, std::max(0.0, radius - d));
            uint8_t* o = &out->rgba[(static_cast<size_t>(y) * size + x) * 4];
            if (n == 0 || cover <= 0.0) continue;  // stays fully transparent
            for (int c = 0; c < 3; ++c) o[c] = static_cast<uint8_t>(acc[c] / n + 0.5);
            o[3] = static_cast<uint8_t>(acc[3] / n * cover + 0.5);
        }
    }
    stbi_image_free(src);
    return true;
}

}  // namespace hwga
