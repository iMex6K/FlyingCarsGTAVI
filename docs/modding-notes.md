# Modding notes

What we found while building this mod, so you do not have to find it again. Everything refers to
**GTA VI Xbox Series build 1.0.2.1** running on a LarpCity-based emulator with **VISE 0.3.1**.
Addresses are RVAs (offset from the game image base). The emulator maps `game_scarlett_master.exe`
as a DLL with a generated name; `plugin/src/game.cpp` shows how to find it by comparing a few known
function prologues.

Treat anything here as "worked for us on this build", not as documentation of the game.

## VISE 0.3.1 from Luau

- `vise.storage.set` writes `bin\scripts\.data\<script>.json` immediately and atomically. A native
  plugin can poll that file; it is the simplest channel from Luau to native code.
- There is no `vise.input.pad_*` and no `vise.on_unload` in 0.3.1 (they came later). Read the
  controller through game natives instead: `PAD::GET_CONTROL_NORMAL` / `PAD::IS_CONTROL_JUST_PRESSED`
  with `("i32,u32")`, control 0 and `joaat("INPUT_...")`.
- `enable_overlay=false` is the VISE default, so `vise.ui.on_hud` draws nothing on a default install.
- `buf` arguments pass the address of a Luau `buffer`. That is how out-structs (UI events) and C strings
  (`_SET_TEXT_LABEL`) are handed to natives.

## Inputs that reach scripts

| Situation | Works | Does not reach scripts |
|---|---|---|
| In a vehicle | `INPUT_VEH_ACCELERATE`, `INPUT_VEH_BRAKE`, `INPUT_VEH_MOVE_LR`, `INPUT_VEH_MOVE_UD`, `INPUT_VEH_HEADLIGHT` (D-pad Right) | D-pad Left / Down |
| On foot | `INPUT_GAME_MENU_LEFT/RIGHT/UP/DOWN`, `INPUT_FRONTEND_*`, `INPUT_PHONE` (D-pad Up) | |

`GET_ENTITY_ROTATION` / `SET_ENTITY_ROTATION` use **radians** in GTA VI (rotation order 2).

## Phone

### Reading phone input

The phone is the UI app `cellphone`. Its script reads input from the UI event queue
`joaat("cellphone") = 0xC44A10D7`. From Luau:

```lua
local event = buffer.create(64)
local ok, found = pcall(vise.native.call, "UIEVENTS::EVENTS_UI_PEEK_MESSAGE", "u32,buf->b", 0xC44A10D7, event)
-- found == true: six u32 words in `event`
```

Peeking does not consume the event; the game still gets it. The same event stays visible for a few
frames, so compare with the previous one.

| Event | Hash | Words |
|---|---|---|
| item focused | `0x984750E7` | `[event, index, item id, list, 0, x]` |
| item selected | `0xB841988C` | `[event, depth, action or item id, ...]` |
| item scrolled into view | `0xDA4D50F6` | `[event, -1, id, ...]` |

Seen in the contacts app:

- Home screen grid ids are `joaat` of the app name (`contacts` = `0xDAAF4950`).
- Selecting a contact gives `[0xB841988C, 0x13, joaat("<contact>"), ...]`, e.g. `joaat("joey")`.
- On the contact card the call button is focused as `joaat("call")` (`0x6273D2ED`); pressing it sends
  another select with the contact's id. That pair is how this mod detects "calling Joey".
- Calling a contact did not start a separate, recognisable script thread, so watching
  `SCRIPT_THREAD_ITERATOR_*` is not a way to detect calls.

`PED::IS_PED_RUNNING_MOBILE_PHONE_TASK(ped, false)` tells you the phone is out; useful to ignore D-pad
combos while the player navigates the phone.

### Renaming a contact

There is no native to add contacts. Renaming an existing one works with VISE's text override:

```lua
vise.native.call("VISE::_SET_TEXT_LABEL", "u32,buf->b", label_hash, cstring("Carl Johnson"))
```

Joey's name appears under the labels `0x8D5A5CBF`, `0xB4E8189D` and `0xF22C2FF3` (found by searching
for the text in `gta6-runtime-hashes/data/texts.tsv`). The list keeps its original sort position
(Joey stays under J) and the contact only exists in Jason's phone.

### Contact pictures

UI pictures by asset id are requested with a 64-bit key: the **first 64-bit half (h1) of
MurmurHash3 x64 128, seed 0**, over the lowercase picture name.

| Name | Key |
|---|---|
| `contact_joey` | `0x13E86F778F0C87F4` |
| `contact_boobie` | `0xE02F129FC333E4E6` |
| `contact_drequan` | `0x4D3BB9A7594ADA64` |
| `app_icon_settings` | `0x6FC7906F07CE87BA` |
| `weather_icon_clouds` | `0x359353AAD1C46E7D` |

The lookup is `void* fn(ui_context, request, uint64 key, place16*)` at RVA `0x4037a10`. When the game
has a loaded texture for the key it calls RVA `0x4036f20`:

```
wrap(heap = *(ui_context + 0x18), texture, 0, kind = *(u32*)(request + 0x10), slot = 0x3fffff, key, &place_copy)
```

Calling that wrapper with your own texture object makes the UI draw your picture. Because the key still
belongs to a real game asset, the UI's size and "loaded" checks pass on their own.

Logging every key that passes the lookup while scrolling the contacts list is a quick way to find the
key of any avatar; most names follow `contact_<name>`.

### Creating a texture

The game creates its 1x1 default textures at `0x141e70010`. The same calls work for any size:

```cpp
uint8_t desc[32] = {};
desc_fn(desc, 0x1c /* R8G8B8A8_UNORM */, width, height, 1, 0, 0xff, 1 /* depth */, 1 /* mips */);  // RVA 0x501f4a0
uint8_t data[48] = {};   // { const void* pixels; uint64 row_pitch; zeros }
void* tex = create_fn(name_hash, desc, 0, 2, data, 8, 0, zero16, 0, 0);                           // RVA 0x5204e60
```

Pixels are RGBA, rows top-down. Add one to the u16 reference count at `texture + 0x46` if the texture
must live for the whole session. We create it lazily on the UI thread (inside the hook).

## Vehicles

### Objects

| What | How |
|---|---|
| Entity from a script handle | `void* fn(const void* handle16)` at RVA `0xd35050` |
| Component index | `u32` at `vehicle + 0x9c` |
| Transmission | `fn(index)` at RVA `0x5056860` returns `T`; gearbox at `T + 0x10` |
| Wheels | `fn(index)` at RVA `0x515d910` returns `W`; count `W + 0x94`, `CWheel*` array `W + 0x98` |

Gearbox (`T + 0x10`): current gear `+0xc4`, next gear `+0xcc`, gear count `+0xd4` (0 = reverse),
ratio table pointer `+0x28` (ratios without final drive), effective overall ratio `+0x84`.

Wheel: angular speed in rad/s at `+0x14`, previous frame at `+0x18`. On the road it is about
2.9 rad/s per m/s of vehicle speed for a normal car.

### Why the engine howls in the air

Recorded over a flight: as soon as the car leaves the ground the wheel speed decays to about 5 rad/s
within a few seconds. The effective ratio walks down to first gear, and with the throttle open the
engine revs against the limiter. `_SET_VEHICLE_MAXIMUM_AND_MINIMUM_GEAR` and writing the gear fields
make no difference, because the gearbox follows the wheels. Writing `speed * factor` to both wheel spin
fields every tick makes the engine, gear changes and sound behave exactly like on the road.

### Top speed in the air

`VEHICLE::GET_VEHICLE_ESTIMATED_MAX_SPEED(h) -> f32` returns the car's road top speed in m/s. With
thrust `a` and drag `k * v^2`, choosing `k = a / v_max^2` makes full throttle end at `v_max`.

## Screen effects

The timecycle modifier `Vehicle_NitrousBoost` (`0xB2DF0F32`, from `ragetools/vi-data`
`timecycles.json`) gives the nitro look:

```lua
vise.native.call("GRAPHICS::_SET_TIMECYCLE_MODIFIER_BY_HASH", "u32->", 0xB2DF0F32)
vise.native.call("GRAPHICS::SET_TIMECYCLE_MODIFIER_STRENGTH", "f32->", strength)  -- values above 1 work
vise.native.call("GRAPHICS::CLEAR_TIMECYCLE_MODIFIER", "->")
```

`CAMERA::SET_GAMEPLAY_CAM_MAX_MOTION_BLUR_STRENGTH_THIS_UPDATE(f32)` adds motion blur for one frame.

## Audio

- MCI (`mciSendString` with `type mpegvideo`) fails inside the emulated game with error 266.
  Decoding MP3 yourself (minimp3) and streaming PCM to `waveOut` works.
- `AUDIO::_TURN_ENTITY_RADIO_OFF(h)` / `_TURN_ENTITY_RADIO_ON(h)` switch the car radio;
  `_GET_ENTITY_RADIO_IS_ON(h, false)` tells you whether to switch it back on.
- `_SET_ENTITY_RADIO_VOLUME` also mutes the engine sound, so do not use it to silence the radio.

## Further reading

A much larger handbook on the game's UI, phone, HUD messages, pictures and script VM circulates in the
community (written for a custom larp fork). It is where we started for the phone event queue and
the picture lookup.
