#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "sk_dsp_grain.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static int g_pass = 0;

#define TEST_ASSERT(cond, msg) do { \
    if (!(cond)) { \
        fprintf(stderr, "FAIL: %s (line %d)\n", msg, __LINE__); \
        exit(1); \
    } else { \
        g_pass++; \
    } \
} while (0)

static void fill_sine(float *buf, size_t len, float freq, float sr) {
    for (size_t i = 0; i < len; i++) {
        buf[i] = sinf(2.0f * (float)M_PI * freq * (float)i / sr);
    }
}

static void check_finite_bounded(const float *buf, int n, float limit, const char *label) {
    for (int i = 0; i < n; i++) {
        if (!isfinite(buf[i]) || fabsf(buf[i]) > limit) {
            fprintf(stderr, "FAIL: %s out of bounds at %d: %f\n", label, i, buf[i]);
            exit(1);
        }
    }
    g_pass++;
}

static void test_unity_eltro(void) {
    enum { SRC_LEN = 4096, OUT_LEN = 2048 };
    float src[SRC_LEN];
    float out[OUT_LEN];
    fill_sine(src, SRC_LEN, 220.0f, 48000.0f);

    sk_grain_init_lut();
    sk_grain_state_t st;
    sk_grain_init(&st, 12345u);

    sk_grain_params_t p = {
        .grain_size = 512.0f,
        .pitch_ratio = 1.0f,
        .tempo_ratio = 1.0f,
        .jitter = 0.0f
    };

    sk_grain_process(&st, &p, src, SRC_LEN, out, OUT_LEN);
    check_finite_bounded(out, OUT_LEN, 1.1f, "unity_eltro");

    /* After initial grain_size warmup, all 4 heads lock to src[i] with unity gain */
    double max_err = 0.0;
    for (int i = 512; i < OUT_LEN; i++) {
        double err = fabs((double)out[i] - (double)src[i]);
        if (err > max_err) max_err = err;
    }
    TEST_ASSERT(max_err < 0.02, "unity_eltro matches source after warmup");
}

static void test_freeze_and_reverse(void) {
    enum { SRC_LEN = 2048, OUT_LEN = 2048 };
    float src[SRC_LEN];
    float out[OUT_LEN];
    fill_sine(src, SRC_LEN, 330.0f, 48000.0f);

    sk_grain_state_t st;
    sk_grain_init(&st, 99u);

    /* Freeze mode (tempo_ratio = 0.0) */
    sk_grain_params_t freeze_p = {
        .grain_size = 512.0f,
        .pitch_ratio = 1.0f,
        .tempo_ratio = 0.0f,
        .jitter = 0.0f
    };
    sk_grain_process(&st, &freeze_p, src, SRC_LEN, out, OUT_LEN);
    check_finite_bounded(out, OUT_LEN, 1.1f, "freeze");

    /* Reverse mode (pitch_ratio = -1.0) + jitter */
    sk_grain_params_t rev_p = {
        .grain_size = 512.0f,
        .pitch_ratio = -1.0f,
        .tempo_ratio = 0.5f,
        .jitter = 64.0f
    };
    sk_grain_process(&st, &rev_p, src, SRC_LEN, out, OUT_LEN);
    check_finite_bounded(out, OUT_LEN, 1.1f, "reverse_jitter");
}

static void test_guards(void) {
    float out[64];
    float src[16] = {0};
    sk_grain_state_t st;
    sk_grain_init(&st, 1u);

    sk_grain_params_t bad = { .grain_size = 0.5f, .pitch_ratio = 1.0f, .tempo_ratio = 1.0f, .jitter = 0.0f };
    sk_grain_process(&st, &bad, src, 16, out, 64);
    TEST_ASSERT(out[0] == 0.0f && out[63] == 0.0f, "grain_size < 1.0f outputs silence");

    sk_grain_params_t ok = { .grain_size = 256.0f, .pitch_ratio = 1.0f, .tempo_ratio = 1.0f, .jitter = 0.0f };
    sk_grain_process(&st, &ok, src, 0, out, 64);
    TEST_ASSERT(out[0] == 0.0f && out[63] == 0.0f, "src_len == 0 outputs silence");
}

int main(void) {
    test_unity_eltro();
    test_freeze_and_reverse();
    test_guards();
    printf("All %d dsp_grain_tests assertions passed!\n", g_pass);
    return 0;
}
