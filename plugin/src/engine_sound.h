// engine_sound.h - makes the engine sound like on the road while the car flies
//
// Why: in the air the game lets the wheels spin down (to about 5 rad/s within a few seconds).
// The gearbox then shifts down to first gear and the engine howls at idle-to-limiter. On the road
// wheel speed is tied to vehicle speed (~2.9 rad/s per m/s for a normal car).
//
// Fix: while the Luau script reports "flying", write a road-like spin to every wheel each tick.
// The factor (rad/s per m/s) is learned per wheel while driving normally.
#pragma once

namespace hwga::engine_sound {

void set_flying(bool flying);  // from the storage link (any thread)
void set_enabled(bool on);     // ini switch
void tick();                   // VISE tick (script thread)

}  // namespace hwga::engine_sound
