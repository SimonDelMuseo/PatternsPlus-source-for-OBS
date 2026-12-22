#pragma once

#include <obs-module.h>

#include <atomic>
#include <cstdint>
#include <string>

enum AudioBand {
    AUDIO_BASS = 0,
    AUDIO_MID,
    AUDIO_TREBLE,
};

struct AudioChannel {
    std::string source;
    obs_weak_source_t *weak = nullptr;
    std::atomic<float> band[3]{};
    std::atomic<uint64_t> last_ns{0};
    float smooth[3] = {0.f, 0.f, 0.f};
    float lp_b[MAX_AUDIO_CHANNELS] = {};
    float lp_b2[MAX_AUDIO_CHANNELS] = {};
    float lp_t[MAX_AUDIO_CHANNELS] = {};
    float lp_t2[MAX_AUDIO_CHANNELS] = {};
};

struct AudioReactive {
    AudioChannel mixer;
    double last_t = 0.0;
    double dt = 0.0;
};

void audio_sync(AudioReactive &a, bool mix_on,
            const std::string &mix_src);

void audio_tick(AudioReactive &a, double t);

float audio_mix(const AudioReactive &a, AudioBand band);

void audio_free(AudioReactive &a);

void audio_fill_list(obs_property_t *list);
