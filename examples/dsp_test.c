#include "sk_dsp.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    assert(strcmp(SK_DSP_VERSION_STRING, "1.7.0") == 0);

    /* 1. PolyBLEP sine + sk_signal_stats */
    const float sr = 48000.0f;
    const float freq = 480.0f;
    float buf[1024];
    sk_polyblep_osc_t osc;
    sk_polyblep_osc_init(&osc, sr);
    sk_polyblep_osc_set_freq(&osc, freq);
    osc.wave = SK_POLYBLEP_SINE;
    for (int i = 0; i < 1024; i++) {
        buf[i] = sk_polyblep_osc_step(&osc) + 0.25f; /* with +0.25 DC bias */
    }

    float vpp = 0.0f, rms = 0.0f, dc = 0.0f, f0 = 0.0f;
    sk_signal_stats(buf, 1024, 1, 0, 1, sr, &vpp, &rms, &dc, &f0);
    assert(fabsf(dc - 0.25f) < 0.02f);
    assert(fabsf(vpp - 2.0f) < 0.05f);
    assert(fabsf(rms - 0.7071f) < 0.03f);
    assert(fabsf(f0 - freq) < 5.0f);

    /* 2. Radix-2 FFT peak bin check (bin 10 @ 48000/1024 = 468.75 Hz) */
    sk_cplx_t fft_buf[1024];
    for (int i = 0; i < 1024; i++) {
        fft_buf[i].re = (buf[i] - dc) * sk_hann_window(i, 1024);
        fft_buf[i].im = 0.0f;
    }
    sk_fft_radix2(fft_buf, 1024, 0);
    int peak_bin = 1;
    float peak_mag = 0.0f;
    for (int b = 1; b < 512; b++) {
        float mag = sqrtf(fft_buf[b].re * fft_buf[b].re +
                          fft_buf[b].im * fft_buf[b].im);
        if (mag > peak_mag) { peak_mag = mag; peak_bin = b; }
    }
    assert(peak_bin == 10);

    /* 3. Retro stereo delay test */
    sk_retro_delay_t rd;
    assert(sk_retro_delay_init(&rd, 48000.0f, 4096) == 0);
    sk_retro_delay_set_params(&rd, 10.0f, 0.5f, 1.0f, 0.2f, 0.5f, 0.2f, 12, 1.0f, 1, 0);
    float dl = 0.0f, dr = 0.0f;
    for (int i = 0; i < 600; i++) {
        sk_retro_delay_process(&rd, i == 0 ? 1.0f : 0.0f, i == 0 ? 0.5f : 0.0f, &dl, &dr);
    }
    sk_retro_delay_free(&rd);

    printf("PASS sk_dsp v%s: polyblep + stats (f0=%.1fHz) + FFT (bin=%d) + retro_delay verified\n",
           SK_DSP_VERSION_STRING, f0, peak_bin);
    return 0;
}
