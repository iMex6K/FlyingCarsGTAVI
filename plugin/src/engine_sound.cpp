// engine_sound.cpp - see engine_sound.h
#include "engine_sound.h"

#include "common.h"
#include "game.h"

#include <atomic>

namespace hwga::engine_sound {

namespace {

constexpr int kMaxWheels = 10;
constexpr float kDefaultFactor = 2.9f;  // rad/s per m/s, wheel radius ~0.34 m

std::atomic<bool> g_flying{false};
std::atomic<bool> g_enabled{true};
float g_factor[kMaxWheels] = {};  // learned rad/s per m/s, 0 = not learned yet
bool g_logged = false;

using ComponentFn = uintptr_t (*)(uint32_t);

}  // namespace

void set_flying(bool flying) { g_flying = flying; }
void set_enabled(bool on) { g_enabled = on; }

void tick() {
    if (!g_enabled.load() || !game::base()) return;

    float speed = 0.0f;
    const uintptr_t vehicle = game::player_vehicle(&speed);
    if (!vehicle || !game::readable(vehicle + game::offs::kVehicleComponentIndex, 4)) return;

    const uint32_t index = *reinterpret_cast<uint32_t*>(vehicle + game::offs::kVehicleComponentIndex);
    const uintptr_t wheels = game::at<ComponentFn>(game::rva::kWheels)(index);
    if (!wheels || !game::readable(wheels + game::offs::kWheelCount, 0x10)) return;

    const int count = *reinterpret_cast<int*>(wheels + game::offs::kWheelCount);
    const uintptr_t list = *reinterpret_cast<uintptr_t*>(wheels + game::offs::kWheelArray);
    if (count <= 0 || count > kMaxWheels || !game::readable(list, count * sizeof(uintptr_t))) return;

    const bool flying = g_flying.load();
    for (int i = 0; i < count; ++i) {
        const uintptr_t wheel = reinterpret_cast<uintptr_t*>(list)[i];
        if (!wheel || !game::readable(wheel + game::offs::kWheelSpin, 8)) continue;
        float* spin = reinterpret_cast<float*>(wheel + game::offs::kWheelSpin);

        if (flying) {
            const float factor = g_factor[i] > 1.0f ? g_factor[i] : kDefaultFactor;
            spin[0] = spin[1] = speed * factor;  // current and previous frame
        } else if (speed > 5.0f && spin[0] > 0.0f) {
            // Learn on the road: slow moving average, ignores wheelspin and locked wheels.
            const float measured = spin[0] / speed;
            if (measured > 1.5f && measured < 6.0f)
                g_factor[i] = g_factor[i] > 0.0f ? g_factor[i] * 0.95f + measured * 0.05f : measured;
        }
    }

    if (flying && !g_logged) {
        log("engine sound: holding %d wheels at road speed (factor %.2f)", count, g_factor[0]);
        g_logged = true;
    } else if (!flying) {
        g_logged = false;
    }
}

}  // namespace hwga::engine_sound
