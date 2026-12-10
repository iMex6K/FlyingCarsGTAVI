<p align="center">
  <img src="docs/images/banner.jpg" alt="Flying Cars for GTA VI" width="100%">
</p>

<h1 align="center">Flying Cars for GTA VI</h1>

<p align="center">
  <a href="https://github.com/iMex6K/herewegoagain/releases/latest"><img src="https://img.shields.io/github/v/release/iMex6K/herewegoagain?style=for-the-badge&label=release&color=ff5c96" alt="Latest release"></a>
  <a href="https://github.com/iMex6K/herewegoagain/releases"><img src="https://img.shields.io/github/downloads/iMex6K/herewegoagain/total?style=for-the-badge&label=downloads&color=ffb347" alt="Downloads"></a>
  <a href="https://github.com/iMex6K/herewegoagain/actions/workflows/build.yml"><img src="https://img.shields.io/github/actions/workflow/status/iMex6K/herewegoagain/build.yml?branch=main&style=for-the-badge&label=build" alt="Build status"></a>
  <a href="LICENSE"><img src="https://img.shields.io/github/license/iMex6K/herewegoagain?style=for-the-badge&color=8a5cff" alt="License"></a>
  <br>
  <img src="https://img.shields.io/badge/GTA%20VI-1.0.2.1-1f1f2e?style=for-the-badge" alt="GTA VI 1.0.2.1">
  <a href="https://github.com/letilav0/VISE"><img src="https://img.shields.io/badge/VISE-0.3.1%2B-1f1f2e?style=for-the-badge" alt="VISE 0.3.1+"></a>
  <a href="https://github.com/iMex6K/herewegoagain/stargazers"><img src="https://img.shields.io/github/stars/iMex6K/herewegoagain?style=for-the-badge&color=ffd678" alt="Stars"></a>
</p>

<p align="center"><b>Call CJ to activate flying cars.</b> The flying cars cheat from GTA San Andreas, brought to GTA VI.</p>

Call "Carl Johnson" on your phone (or type `RIPAZHA`), hear *"Ah shit, here we go again"*, pull the nose
up at speed and your car takes off. It flies the San Andreas way: it goes where the nose points, keeps
its momentum, slides through turns and loses lift when it gets too slow. A few seconds after take-off
the radio goes quiet and your own flight song fades in. At top speed the screen picks up the game's
nitro look.

<p align="center"><b><a href="https://streamable.com/aare53">▶ Watch the demo video</a></b></p>

<p align="center">
  <img src="docs/images/flying-city.jpg" alt="Flying between the skyscrapers downtown" width="49%">
  <img src="docs/images/flying-airport.jpg" alt="Flying over the airport at sunset" width="49%">
</p>
<p align="center">
  <img src="docs/images/phone-contact.jpg" alt="The Carl Johnson contact in the phone" width="40%">
  <br>
  <sub>Call "Carl Johnson" in your contacts to switch the cheat on or off.</sub>
</p>

> **No music, sounds or pictures included.** The song, the voice line and CJ's picture you see in the
> video and screenshots are copyrighted, so they are not in this repository. Add your own files, see
> [Your own sounds and picture](#your-own-sounds-and-picture).

> Single-player fun mod. Not affiliated with or endorsed by Rockstar Games or Take-Two.

## Features

- Toggle by **phone call**: the contact "Joey" is renamed to "Carl Johnson", with your own picture
- Toggle by **keyboard** (`RIPAZHA` or `Ctrl` + `Shift` + `U`) or **controller** (D-pad combo)
- San Andreas style flight model: momentum, sliding, banking, lift that depends on speed
- The car keeps its normal acceleration, brakes and top speed in the air
- The engine sounds like on the road while flying (no howling at the rev limiter)
- No more spinning after a bump: the script owns the car's rotation in the air
- Optional flight song with fade in and out, radio switches off and back on
- Optional activation sound and a small on-screen message
- Nitro screen effect that builds up at top speed
- Cheat always starts switched off

## Requirements

- GTA VI, Xbox Series build **1.0.2.1**, running on a LarpCity-based emulator (tested with CNF / LarpCity v1.2.6)
- [VISE](https://github.com/letilav0/VISE) **0.3.1** or newer with `vise-luau.asi` (the Luau script runtime)

The script on its own gives you flying cars, the keyboard and controller combos and the phone contact name.
The plugin adds sound, music, the message, the engine sound fix and the contact picture. Without
build 1.0.2.1 the plugin's game features switch themselves off and only sound and message remain.

## Installation

1. Download the latest release (or build it yourself, see below).
2. Copy the contents of the `bin` folder into your emulator's `bin` folder (the folder with `vise.ini`):

   ```
   bin\scripts\FlyingCars.luau
   bin\plugins\FlyingCars.asi
   bin\plugins\FlyingCars\FlyingCars.ini
   ```

3. Add your own media to `bin\plugins\FlyingCars\` (see next section). All of it is optional.
4. Start the game. `bin\vise.log` should contain `FlyingCars: loaded, cheat is OFF`.

**Upgrading from 1.0 ("Here We Go Again")?** The mod was renamed. Delete the old
`bin\scripts\HereWeGoAgain.luau`, `bin\plugins\HereWeGoAgain.asi` and move your media and ini from
`bin\plugins\HereWeGoAgain\` to `bin\plugins\FlyingCars\` (rename the ini to `FlyingCars.ini`).

The script reloads by itself when you save it, the plugin only loads at game start.

### Your own sounds and picture

This repository contains **no music, sounds or pictures**, because the ones that make this mod fun are
copyrighted. Put your own files next to the ini:

| File | Used for | Notes |
|---|---|---|
| `music.mp3` | Song that plays while flying | Any MP3. Loops until you land. Volume in the ini. |
| `activate.mp3` | Sound when the cheat turns on | Any MP3, for example a short voice line. |
| `contact.png` or `contact.jpg` | Picture of the "Carl Johnson" contact | Any size. It is cropped to a centred square and cut to a circle. |

Missing files are simply skipped.

## Controls

| Action | Keyboard | Controller |
|---|---|---|
| Cheat on / off | type `RIPAZHA`, or `Ctrl` + `Shift` + `U` | on foot: D-pad Left, Right, Left, Right, Down; in a car: D-pad Right three times quickly |
| Cheat on / off by phone | Contacts, "Carl Johnson", Call | same |
| Take off | get to about 60 km/h, then `Num5` or `Arrow Down` | get to about 60 km/h, then pull the left stick back |
| Nose down | `Num8` or `Arrow Up` | push the left stick forward |
| Turn | `A` / `D` | left stick |
| Throttle / brake | `W` / `S` | RT / LT |

Land on all four wheels and the game takes over the car again.

## Settings

- **Flight model, combos, music timing, nitro effect:** the `CFG` table at the top of
  `FlyingCars.luau`. Every value has a comment. Save the file and VISE reloads it.
- **Volumes, fades, message duration, engine sound fix, contact picture:**
  `bin\plugins\FlyingCars\FlyingCars.ini`.

## How it works

```
FlyingCars.luau  --vise.storage-->  bin\scripts\.data\FlyingCars.json  --polled by-->  FlyingCars.asi
(cheat, flight, phone)                 (flying, music_on, sfx_seq, toast...)                 (audio, message, engine, picture)
```

**The script** ([`scripts/FlyingCars.luau`](scripts/FlyingCars.luau)) runs every frame on the game's
script thread through VISE. While the car is airborne it reads the stick and pedals, computes pitch, yaw
and roll itself and writes rotation and velocity back with `SET_ENTITY_ROTATION` and
`SET_ENTITY_VELOCITY`. Gravity still comes from the game. Lift grows with speed squared, air drag is set
so that full throttle ends at the car's own top speed (`GET_VEHICLE_ESTIMATED_MAX_SPEED`).

**The plugin** ([`plugin/src`](plugin/src)) is a native VISE plugin. VISE has no channel from Luau to
plugins, but it saves `vise.storage` to disk on every write, so the plugin simply polls that JSON file.

| File | Purpose |
|---|---|
| `main.cpp` | Plugin entry, worker thread that follows the script state |
| `storage_link.cpp` | Reads the vise.storage JSON |
| `audio.cpp` | MP3 decoding (minimp3) and playback with fades (waveOut) |
| `message.cpp` | Small click-through window over the game for "Cheat activated" |
| `engine_sound.cpp` | Keeps the wheels spinning at road speed while flying |
| `contact_picture.cpp`, `image.cpp` | Replaces Joey's phone picture with yours |
| `game.cpp`, `detour.cpp` | Finding the game image, calling natives, a minimal function hook |

## Notes for other modders

Everything we learned on the way, with the exact hashes and offsets, is in
[`docs/modding-notes.md`](docs/modding-notes.md). The short version:

- **Reading the phone from Luau.** `UIEVENTS::EVENTS_UI_PEEK_MESSAGE("u32,buf->b")` on the queue
  `0xC44A10D7` (`joaat("cellphone")`) copies the newest phone UI event (six u32 words) without consuming
  it. Focus events carry the focused item's id, select events the chosen action or item. Contact and
  button ids are `joaat` of plain names (`"joey"`, `"call"`).
- **Renaming things.** `VISE::_SET_TEXT_LABEL(label, text)` replaces any game text by label hash. Label
  hashes for the visible text can be found in `shyncf-source/gta6-runtime-hashes` (`data/texts.tsv`).
- **Phone pictures.** UI pictures are requested by a 64-bit asset key: the **first half** (h1) of
  MurmurHash3 x64 128 with seed 0 over the lowercase picture name (`contact_joey`,
  `app_icon_settings`, ...). Hooking the lookup at RVA `0x4037a10` and handing the UI your own texture
  works.
- **Making a texture.** The game's own recipe for its 1x1 default textures works for any size: a
  description from RVA `0x501f4a0`, then RVA `0x5204e60` with a pointer to RGBA8 pixels.
- **Why airborne cars howl.** The wheels spin down in the air, the gearbox falls back to first gear and
  the engine revs out. Forcing gears does not help; writing a road-like spin to each wheel
  (`CWheel + 0x14`) does.
- **Things that do not work** (so you do not have to try): MCI MP3 playback inside the emulator
  (error 266), VISE's Luau pad API in 0.3.1 (not there), the D-pad Left/Down in a car (they never reach
  scripts), `_SET_VEHICLE_MAXIMUM_AND_MINIMUM_GEAR` against the airborne downshift.

## Building

The plugin is built with MinGW-w64 (Linux, WSL or MSYS2):

```bash
sudo apt install g++-mingw-w64-x86-64
./plugin/build.sh          # -> plugin/build/FlyingCars.asi
```

GitHub Actions builds every push and pull request and uploads a ready-to-copy `bin` folder as an
artifact. To check the script, the VISE repository ships a validator:
`python3 scripts/validate-luau-scripts.py FlyingCars.luau --strict`.

## Kurzanleitung (Deutsch)

1. Inhalt des `bin`-Ordners aus dem Release in den `bin`-Ordner des Emulators kopieren (dort, wo `vise.ini` liegt).
2. Eigene Dateien nach `bin\plugins\FlyingCars\` legen: `music.mp3` (Lied beim Fliegen),
   `activate.mp3` (Sound beim Aktivieren), `contact.png` (Bild für den Kontakt). Alles optional.
3. Spiel starten, im Handy "Carl Johnson" anrufen oder `RIPAZHA` tippen. Mit etwa 60 km/h die Nase hochziehen.

Wer Version 1.0 ("Here We Go Again") installiert hat: die alten `HereWeGoAgain`-Dateien löschen und eigene
Dateien nach `bin\plugins\FlyingCars\` verschieben.

Die Meldung "Cheat aktiviert" erscheint auf Deutsch, wenn Windows auf Deutsch eingestellt ist.

## Credits

Made by iMex6K, built with the help of Claude. Thanks to the authors of VISE, minimp3, stb_image,
ragetools/vi-data and gta6-runtime-hashes. See [`THIRD_PARTY_NOTICES.md`](THIRD_PARTY_NOTICES.md).

Licensed under the [MIT License](LICENSE).
