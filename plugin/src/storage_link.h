// storage_link.h - reads the values the Luau script stores with vise.storage
//
// VISE writes vise.storage atomically to bin\scripts\.data\<script>.json on every set, so the file
// works as a one-way channel from the script to this plugin. It is polled by modification time.
#pragma once

#include <string>

namespace hwga {

struct ScriptState {
    bool flying = false;
    bool music_on = false;
    long sfx_seq = 0;
    long toast_seq = 0;
    std::string toast;  // message id, e.g. "cheat_on"
};

// Returns true and fills `out` when the file changed since the last successful call.
bool poll_script_state(ScriptState* out);

}  // namespace hwga
