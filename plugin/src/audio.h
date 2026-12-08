// audio.h - MP3 playback with fades (minimp3 + waveOut)
//
// MCI ("mpegvideo") fails inside the emulated game with error 266, so the plugin decodes MP3 itself
// and streams PCM to waveOut.
#pragma once

#include "common.h"

#include <mmsystem.h>

#include <string>
#include <vector>

namespace hwga {

struct Pcm {
    std::vector<short> samples;  // interleaved
    int channels = 2;
    int rate = 44100;
    bool ok = false;
};

Pcm decode_mp3(const std::wstring& path);

// One playing sound. Call pump() regularly (every ~15 ms) to keep the buffers filled.
class Voice {
public:
    ~Voice() { stop(); }
    bool start(const Pcm* pcm, bool loop, float gain);
    void fade_to(float gain, int milliseconds);
    void pump();
    void stop();
    bool active() const { return out_ != nullptr; }
    float gain() const { return gain_; }

private:
    static constexpr int kBuffers = 4;
    static constexpr int kFramesPerBuffer = 4096;

    const Pcm* pcm_ = nullptr;
    HWAVEOUT out_ = nullptr;
    WAVEHDR headers_[kBuffers]{};
    std::vector<short> buffers_[kBuffers];
    size_t position_ = 0;  // in samples
    bool loop_ = false;
    bool ending_ = false;
    float gain_ = 0.0f, target_ = 0.0f, step_ = 0.0f;  // step per frame
};

}  // namespace hwga
