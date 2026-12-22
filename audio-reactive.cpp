#include "audio-reactive.hpp"

#include <media-io/audio-io.h>
#include <util/platform.h>

#include <cmath>

#define BASS_HZ 140.0f
#define TREBLE_HZ 3200.0f

static uint32_t audio_rate(void)
{
    audio_t *a = obs_get_audio();
    uint32_t rate = a ? audio_output_get_sample_rate(a) : 0;
    return rate ? rate : 48000;
}

static float rms_level(double energy, size_t n)
{
    const double rms = sqrt(energy / (double)n);
    double l = (20.0 * log10(rms + 1e-9) + 60.0) / 60.0;
    if (l < 0.0)
        l = 0.0;
    else if (l > 1.0)
        l = 1.0;
    return (float)l;
}

static void audio_cb(void *param, obs_source_t *,
             const struct audio_data *data, bool muted)
{
    auto *ch = static_cast<AudioChannel *>(param);
    const float rate = (float)audio_rate();
    const float ka = 1.0f - expf(-6.2831853f * BASS_HZ / rate);
    const float kb = 1.0f - expf(-6.2831853f * TREBLE_HZ / rate);

    double eb = 0.0;
    double em = 0.0;
    double et = 0.0;
    size_t n = 0;
    for (int p = 0; p < MAX_AUDIO_CHANNELS; p++) {
        const float *in = (const float *)data->data[p];
        if (!in)
            continue;
        for (uint32_t i = 0; i < data->frames; i++) {
            const float x = muted ? 0.0f : in[i];
            ch->lp_b[p] += ka * (x - ch->lp_b[p]);
            ch->lp_b2[p] += ka * (ch->lp_b[p] - ch->lp_b2[p]);
            ch->lp_t[p] += kb * (x - ch->lp_t[p]);
            ch->lp_t2[p] += kb * (ch->lp_t[p] - ch->lp_t2[p]);
            const float bass = ch->lp_b2[p];
            const float mid = ch->lp_t2[p] - ch->lp_b2[p];
            const float treb = x - ch->lp_t2[p];
            eb += (double)bass * bass;
            em += (double)mid * mid;
            et += (double)treb * treb;
            n++;
        }
    }
    if (!n)
        return;

    ch->band[AUDIO_BASS].store(rms_level(eb, n),
                    std::memory_order_relaxed);
    ch->band[AUDIO_MID].store(rms_level(em, n),
                   std::memory_order_relaxed);
    ch->band[AUDIO_TREBLE].store(rms_level(et, n),
                      std::memory_order_relaxed);
    ch->last_ns.store(os_gettime_ns(), std::memory_order_relaxed);
}

static void channel_detach(AudioChannel &ch)
{
    if (ch.weak) {
        obs_source_t *src = obs_weak_source_get_source(ch.weak);
        if (src) {
            obs_source_remove_audio_capture_callback(src, audio_cb,
                                 &ch);
            obs_source_release(src);
        }
        obs_weak_source_release(ch.weak);
        ch.weak = nullptr;
    }
    ch.source.clear();
    for (int i = 0; i < 3; i++)
        ch.band[i].store(0.0f, std::memory_order_relaxed);
}

static void channel_attach(AudioChannel &ch)
{
    if (ch.source.empty())
        return;
    obs_source_t *src = obs_get_source_by_name(ch.source.c_str());
    if (!src)
        return;
    ch.weak = obs_source_get_weak_source(src);
    obs_source_add_audio_capture_callback(src, audio_cb, &ch);
    obs_source_release(src);
    ch.last_ns.store(os_gettime_ns(), std::memory_order_relaxed);
}

static bool channel_alive(const AudioChannel &ch)
{
    if (!ch.weak)
        return false;
    obs_source_t *src = obs_weak_source_get_source(ch.weak);
    if (!src)
        return false;
    obs_source_release(src);
    return true;
}

static void channel_sync(AudioChannel &ch, bool on,
                 const std::string &name)
{
    const bool want = on && !name.empty();
    if (!want) {
        channel_detach(ch);
        return;
    }
    if (ch.source == name && channel_alive(ch))
        return;
    channel_detach(ch);
    ch.source = name;
    channel_attach(ch);
}

void audio_sync(AudioReactive &a, bool mix_on,
            const std::string &mix_src)
{
    channel_sync(a.mixer, mix_on, mix_src);
}

void audio_tick(AudioReactive &a, double t)
{
    double dt = t - a.last_t;
    a.last_t = t;
    if (dt < 0.0)
        dt = 0.0;
    else if (dt > 0.1)
        dt = 0.1;
    a.dt = dt;

    const uint64_t now = os_gettime_ns();
    AudioChannel &ch = a.mixer;
    const uint64_t last =
        ch.last_ns.load(std::memory_order_relaxed);
    const bool stale =
        last == 0 || (now - last) > 500000000ULL;
    for (int b = 0; b < 3; b++) {
        const float target =
            stale ? 0.0f
                  : ch.band[b].load(std::memory_order_relaxed);
        const float tau =
            target > ch.smooth[b] ? 0.02f : 0.12f;
        const float k =
            (float)(1.0 - exp(-(double)dt / (double)tau));
        ch.smooth[b] += (target - ch.smooth[b]) * k;
    }
}

float audio_mix(const AudioReactive &a, AudioBand band)
{
    return a.mixer.smooth[band];
}

void audio_free(AudioReactive &a)
{
    channel_detach(a.mixer);
}

struct audio_enum_ctx {
    obs_property_t *list;
};

static bool add_audio_item(void *param, obs_source_t *src)
{
    auto *ctx = static_cast<audio_enum_ctx *>(param);
    if (!(obs_source_get_output_flags(src) & OBS_SOURCE_AUDIO))
        return true;
    const char *name = obs_source_get_name(src);
    if (name && *name)
        obs_property_list_add_string(ctx->list, name, name);
    return true;
}

void audio_fill_list(obs_property_t *list)
{
    if (!list)
        return;
    audio_enum_ctx ctx{list};
    obs_enum_sources(add_audio_item, &ctx);
}
