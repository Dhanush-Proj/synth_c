#include "notes.h"
#include <alsa/asoundlib.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct Voice Voice;
typedef double (*Waveform)(unsigned long long t, float freq);

struct Voice {
    float freq_ratio; // 1.0 = fundamental, 0.5 = octave below, 2.0 = octave above
    float volume;
    Waveform wave;
    int enabled;
};

typedef struct {
    Voice voices[MAX_VOICES];
    float master_freq;
    unsigned long long t;
    int running;
} SynthEngine;
double wave_sine(unsigned long long t, float f) {
    return sin(2.0 * M_PI * f * (double)t / SAMPLE_RATE);
}

double wave_square(unsigned long long t, float f) {
    return (sin(2.0 * M_PI * f * (double)t / SAMPLE_RATE) > 0) ? 0.7 : -0.7;
}

double wave_saw(unsigned long long t, float f) {
    double tm = (double)t / SAMPLE_RATE;
    return 2.0 * (tm * f - floor(0.5 + tm * f));
}

double wave_tri(unsigned long long t, float f) {
    double tm = (double)t / SAMPLE_RATE;
    return 2.0 * fabs(2.0 * (tm * f - floor(tm * f + 0.5))) - 1.0;
}
void* synth_thread(void* arg) {
    SynthEngine *eng = (SynthEngine*)arg;
    snd_pcm_t *handle;
    snd_pcm_open(&handle, "default", SND_PCM_STREAM_PLAYBACK, 0);
    snd_pcm_set_params(handle, SND_PCM_FORMAT_S16_LE, SND_PCM_ACCESS_RW_INTERLEAVED, 1, SAMPLE_RATE, 1, 500000);

    short buffer[CHUNK_SIZE];
    while (eng->running) {
        for (int i = 0; i < CHUNK_SIZE; i++) {
            double mixed_sample = 0;

            for (int v = 0; v < MAX_VOICES; v++) {
                if (eng->voices[v].enabled && eng->master_freq > 0) {
                    float target_f = eng->master_freq * eng->voices[v].freq_ratio;
                    mixed_sample += eng->voices[v].wave(eng->t, target_f) * eng->voices[v].volume;
                }
            }

            // Hard Limiter to prevent digital clipping
            if (mixed_sample > 1.0) mixed_sample = 1.0;
            if (mixed_sample < -1.0) mixed_sample = -1.0;

            buffer[i] = (short)(mixed_sample * 32767.0);
            eng->t++;
        }
        snd_pcm_writei(handle, buffer, CHUNK_SIZE);
    }
    snd_pcm_close(handle);
    return NULL;
}