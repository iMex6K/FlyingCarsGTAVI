// message.h - small on-screen message in the top-left corner of the game window
//
// VISE's own overlay is off by default, and the game's help box was too large, so the plugin shows a
// small click-through layered window above the game window for a few seconds.
#pragma once

#include <string>

namespace hwga::message {

void start();  // creates the UI thread
void stop();

// Shows the text for a message id ("cheat_on", "cheat_off") in the Windows display language
// (German or English).
void show(const std::string& id, int milliseconds);

}  // namespace hwga::message
