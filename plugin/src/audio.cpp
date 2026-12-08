// audio.cpp - see audio.h
#include "common.h"

#include "audio.h"

#include <algorithm>

#define MINIMP3_IMPLEMENTATION
#include "minimp3_ex.h"

namespace hwga {

Pcm decode_mp3(const std::wstring& path) {
    Pcm pcm;
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return pcm;
    const DWORD size = GetFileSize(h, nullptr);
    std::vector<unsigned char> file(size);
    DWORD read = 0;
    ReadFile(h, file.data(), size, &read, nullptr);
    CloseHandle(h);

    static mp3dec_t decoder;
    mp3dec_file_info_t info{};
    if (mp3dec_load_buf(&decoder, file.data(), read, &info, nullptr, nullptr) == 0 && info.buffer && info.samples) {
        pcm.samples.assign(info.buffer, info.buffer + info.samples);
        pcm.channels = info.channels;
        pcm.rate = info.hz;
        pcm.ok = true;
    }
    free(info.buffer);
    return pcm;
}

bool Voice::start(const Pcm* pcm, bool loop, float gain) {
    stop();
    pcm_ = pcm;
    loop_ = loop;
    position_ = 0;
    gain_ = target_ = gain;
    ending_ = false;

    WAVEFORMATEX wf{};
    wf.wFormatTag = WAVE_FORMAT_PCM;
    wf.nChannels = static_cast<WORD>(pcm->channels);
    wf.nSamplesPerSec = pcm->rate;
    wf.wBitsPerSample = 16;
    wf.nBlockAlign = wf.nChannels * 2;
    wf.nAvgBytesPerSec = wf.nSamplesPerSec * wf.nBlockAlign;
    const MMRESULT r = waveOutOpen(&out_, WAVE_MAPPER, &wf, 0, 0, CALLBACK_NULL);
    if (r != MMSYSERR_NOERROR) {
        log("audio: waveOutOpen failed (%u)", static_cast<unsigned>(r));
        out_ = nullptr;
        return false;
    }
    for (int i = 0; i < kBuffers; ++i) {
        buffers_[i].assign(static_cast<size_t>(kFramesPerBuffer) * pcm->channels, 0);
        headers_[i] = WAVEHDR{};
        headers_[i].lpData = reinterpret_cast<LPSTR>(buffers_[i].data());
        headers_[i].dwBufferLength = static_cast<DWORD>(buffers_[i].size() * sizeof(short));
        waveOutPrepareHeader(out_, &headers_[i], sizeof(WAVEHDR));
        headers_[i].dwFlags |= WHDR_DONE;  // empty, ready to be filled by pump()
    }
    return true;
}

void Voice::fade_to(float gain, int milliseconds) {
    target_ = gain;
    const float frames = pcm_ ? pcm_->rate * (milliseconds / 1000.0f) : 1.0f;
    step_ = frames > 1.0f ? 1.0f / frames : 1.0f;
}

void Voice::stop() {
    if (!out_) return;
    waveOutReset(out_);
    for (WAVEHDR& h : headers_) waveOutUnprepareHeader(out_, &h, sizeof(WAVEHDR));
    waveOutClose(out_);
    out_ = nullptr;
}

void Voice::pump() {
    if (!out_) return;
    const int channels = pcm_->channels;
    const size_t total = pcm_->samples.size();
    bool all_done = true;

    for (int i = 0; i < kBuffers; ++i) {
        if (!(headers_[i].dwFlags & WHDR_DONE)) {
            all_done = false;
            continue;
        }
        if (ending_) continue;

        short* out = buffers_[i].data();
        for (int f = 0; f < kFramesPerBuffer; ++f) {
            if (gain_ < target_) gain_ = std::min(target_, gain_ + step_);
            else if (gain_ > target_) gain_ = std::max(target_, gain_ - step_);
            for (int c = 0; c < channels; ++c) {
                const short v = position_ < total ? pcm_->samples[position_++] : 0;
                const int x = static_cast<int>(v * gain_);
                out[f * channels + c] = static_cast<short>(x > 32767 ? 32767 : (x < -32768 ? -32768 : x));
            }
            if (position_ >= total) {
                if (loop_) position_ = 0;
                else ending_ = true;
            }
        }
        headers_[i].dwFlags &= ~WHDR_DONE;
        waveOutWrite(out_, &headers_[i], sizeof(WAVEHDR));
        all_done = false;
    }
    if (ending_ && all_done) stop();
}

}  // namespace hwga
