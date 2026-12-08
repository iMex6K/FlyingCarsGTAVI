// contact_picture.h - shows your own picture for the "Carl Johnson" contact (formerly Joey)
//
// Phone avatars are requested by a 64-bit asset key: the first half of MurmurHash3 x64 128
// (seed 0) of the lowercase picture name. Joey's avatar is "contact_joey".
// The plugin hooks the game's picture-by-asset-key lookup. For Joey's key it hands the UI a
// texture made from contact.png / contact.jpg instead; every other key goes to the game.
#pragma once

namespace hwga::contact_picture {

// Loads the picture and installs the hook. Does nothing when no picture file exists.
void install();

}  // namespace hwga::contact_picture
