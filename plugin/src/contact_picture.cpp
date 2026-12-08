// contact_picture.cpp - see contact_picture.h
#include "contact_picture.h"

#include "common.h"
#include "detour.h"
#include "game.h"
#include "image.h"

#include <cstring>

namespace hwga::contact_picture {

namespace {

constexpr uint64_t kJoeyAvatarKey = 0x13e86f778f0c87f4ull;  // MurmurHash3_x64_128("contact_joey", 0).h1
constexpr int kSize = 256;                                  // square, like the game's avatars
constexpr uint8_t kFormatRGBA8 = 0x1c;                      // DXGI_FORMAT_R8G8B8A8_UNORM
constexpr uint32_t kNoSlot = 0x3fffff;                      // "texture is not in a texture store slot"

// void* lookup(ui_context, request, asset_key, place16*) - returns the UI's image for the key
using AssetPictureFn = void* (*)(void* ui_context, void* request, uint64_t key, void* place);
// Same calling convention as the 1x1 default textures at 0x141e70010.
using TextureDescFn = void (*)(void* desc, uint8_t format, uint32_t width, uint32_t height, uint32_t a5, uint8_t a6,
                               uint8_t a7, uint32_t depth, uint8_t mips);
using TextureCreateFn = void* (*)(uint64_t name, const void* desc, uint64_t a3, uint32_t mapping, const void* data,
                                  uint32_t bind, uint8_t a7, const void* zero16, uint64_t z1, uint64_t z2);
using WrapTextureFn = void* (*)(void* heap, void* texture, uint32_t a3, uint32_t kind, uint32_t slot, uint64_t key,
                                void* place16);

// The first 15 bytes of the lookup (push r14; push rsi; push rdi; push rbx; sub rsp,58h;
// mov rdi,rcx; mov rcx,r8). Position independent, so they can run from the trampoline.
const uint8_t kLookupPrologue[] = {0x41, 0x56, 0x56, 0x57, 0x53, 0x48, 0x83, 0xEC,
                                   0x58, 0x48, 0x89, 0xCF, 0x4C, 0x89, 0xC1};

AssetPictureFn g_original = nullptr;
Image g_picture;                // pixels stay alive for the whole session
void* g_texture = nullptr;      // created on first use, on the UI thread
bool g_texture_failed = false;

// Creates a game texture from g_picture. Runs on the UI thread inside the hook.
void* create_texture() {
    alignas(16) uint8_t desc[32] = {};
    game::at<TextureDescFn>(game::rva::kTextureDesc)(desc, kFormatRGBA8, kSize, kSize, 1, 0, 0xff, 1, 1);

    // Initial data: {pixels, row pitch, zero...}
    alignas(16) uint8_t data[48] = {};
    const void* pixels = g_picture.rgba.data();
    const uint64_t pitch = kSize * 4;
    std::memcpy(data, &pixels, sizeof pixels);
    std::memcpy(data + 8, &pitch, sizeof pitch);

    alignas(16) const uint8_t zero16[16] = {};
    void* tex = game::at<TextureCreateFn>(game::rva::kTextureCreate)(0x4857474143414e54ull /* debug name */, desc, 0,
                                                                     2, data, 8, 0, zero16, 0, 0);
    if (!tex || !game::readable(reinterpret_cast<uintptr_t>(tex), 0x48)) return nullptr;

    // One extra reference (u16 at +0x46) so the UI never frees our texture.
    InterlockedIncrement16(reinterpret_cast<SHORT*>(static_cast<uint8_t*>(tex) + 0x46));
    log("contact picture: texture created");
    return tex;
}

void* hooked_lookup(void* ui_context, void* request, uint64_t key, void* place) {
    if (key == kJoeyAvatarKey && ui_context && request && place && !g_texture_failed) {
        if (!g_texture) {
            g_texture = create_texture();
            g_texture_failed = g_texture == nullptr;
            if (g_texture_failed) log("contact picture: could not create the texture, using the game's picture");
        }
        if (g_texture) {
            // Same call the original makes once it found a loaded texture for the key.
            alignas(16) uint8_t place_copy[16];
            std::memcpy(place_copy, place, sizeof place_copy);
            void* heap = *reinterpret_cast<void**>(static_cast<uint8_t*>(ui_context) + 0x18);
            const uint32_t kind = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(request) + 0x10);
            void* image = game::at<WrapTextureFn>(game::rva::kWrapTexture)(heap, g_texture, 0, kind, kNoSlot, key,
                                                                         place_copy);
            if (image) return image;
        }
    }
    return g_original(ui_context, request, key, place);
}

}  // namespace

void install() {
    if (!game::base()) return;

    const wchar_t* names[] = {L"contact.png", L"contact.jpg", L"contact.jpeg"};
    std::wstring path;
    for (const wchar_t* n : names) {
        if (file_exists(g_paths.data_dir + n)) {
            path = g_paths.data_dir + n;
            break;
        }
    }
    if (path.empty()) {
        log("contact picture: no contact.png in the plugin folder, keeping the game's picture");
        return;
    }
    if (!load_round_avatar(path, kSize, &g_picture)) {
        log("contact picture: could not read the picture file");
        return;
    }

    void* target = reinterpret_cast<void*>(game::base() + game::rva::kAssetPicture);
    void* trampoline = install_detour(target, reinterpret_cast<void*>(&hooked_lookup), kLookupPrologue,
                                      sizeof kLookupPrologue);
    if (!trampoline) {
        log("contact picture: unexpected bytes at the picture lookup, feature disabled");
        return;
    }
    g_original = reinterpret_cast<AssetPictureFn>(trampoline);
    log("contact picture: active");
}

}  // namespace hwga::contact_picture
