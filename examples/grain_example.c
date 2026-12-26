/**
 * 4-Head Eltro-Style Granular & Rate-Changer Example
 * Demonstrates Eltro pitch shifting, slow time-stretch, freeze, and reverse granular cloud.
 * Compile: cc -O2 -I. examples/grain_example.c sk_dsp_grain.c -lm -o grain_example
 */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "sk_dsp.h"
#include "sk_dsp_grain.h"

static void write_wav_16(const char *filename, const int16_t *pcm, int n, int sr) {
    FILE *f = fopen(filename, "wb");
    if (!f) return;
    int data_size = n * (int)sizeof(int16_t);
    int file_size = 36 + data_size;
    int byte_rate = sr * 2;
    int16_t fmt = 1, ch = 1, align = 2, bps = 16;
    int chunk1_size = 16;

    fwrite("RIFF", 1, 4, f); fwrite(&file_size, 4, 1, f); fwrite("WAVE", 1, 4, f);
    fwrite("fmt ", 1, 4, f); fwrite(&chunk1_size, 4, 1, f); fwrite(&fmt, 2, 1, f);
    fwrite(&ch, 2, 1, f);   fwrite(&sr, 4, 1, f);         fwrite(&byte_rate, 4, 1, f);
    fwrite(&align, 2, 1, f); fwrite(&bps, 2, 1, f);
    fwrite("data", 1, 4, f); fwrite(&data_size, 4, 1, f); fwrite(pcm, 2, (size_t)n, f);
    fclose(f);
    printf("Wrote %s (%.2f seconds)\n", filename, (double)n / sr);
}

int main(void) {
    const int sr = 48000;
    const int src_len = sr * 2; /* 2-second Karplus-Strong arpeggio source */
    float *src = (float *)calloc((size_t)src_len, sizeof(float));
    if (!src) return 1;

    const float notes[4] = { 220.0f, 261.63f, 329.63f, 440.0f };
    sk_karplus_t ks;
    sk_karplus_init(&ks, (float)sr);
    ks.damping = 0.30f;
    ks.feedback = 0.996f;
    sk_rng_t rng;
    sk_rng_init(&rng, 42u);

    const int note_len = src_len / 4;
    for (int k = 0; k < 4; k++) {
        sk_karplus_pluck(&ks, notes[k], 0.9f, 0.25f, 0.65f, &rng);
        for (int i = 0; i < note_len; i++) {
            src[k * note_len + i] = sk_karplus_step(&ks);
        }
    }

    const int seg_len = sr * 2; /* 4 segments x 2s = 8s */
    const int total_len = seg_len * 4;
    float *fbuf = (float *)calloc((size_t)seg_len, sizeof(float));
    int16_t *pcm = (int16_t *)calloc((size_t)total_len, sizeof(int16_t));
    if (!fbuf || !pcm) { free(src); free(fbuf); free(pcm); return 1; }

    sk_grain_init_lut();
    sk_grain_state_t st;
    sk_grain_init(&st, 777u);

    const sk_grain_params_t modes[4] = {
        { .grain_size = 1200.0f, .pitch_ratio = 1.0f,   .tempo_ratio = 1.0f,  .jitter = 0.0f   }, /* 1:1 Eltro */
        { .grain_size = 1200.0f, .pitch_ratio = 1.498f, .tempo_ratio = 1.0f,  .jitter = 0.0f   }, /* +7 semitones */
        { .grain_size = 2048.0f, .pitch_ratio = 1.0f,   .tempo_ratio = 0.0f,  .jitter = 128.0f }, /* Freeze cloud */
        { .grain_size = 1536.0f, .pitch_ratio = -1.0f,  .tempo_ratio = 0.5f,  .jitter = 256.0f }  /* Reverse cloud */
    };

    for (int m = 0; m < 4; m++) {
        sk_grain_process(&st, &modes[m], src, (size_t)src_len, fbuf, seg_len);
        for (int i = 0; i < seg_len; i++) {
            pcm[m * seg_len + i] = (int16_t)(sk_softclip_cubic(fbuf[i], 1.0f) * 28000.0f);
        }
    }

    write_wav_16("grain_demo.wav", pcm, total_len, sr);
    free(src);
    free(fbuf);
    free(pcm);
    return 0;
}
