# sk_dsp

Header-only C11 audio DSP, physical modeling synthesis, and spectral/signal analysis library (`v1.6.0`).

## What This Is

`sk_dsp.h` is a single-header, zero-dependency C11 DSP toolkit containing:
- **Bandlimited Oscillators**: PolyBLEP saw, pulse, triangle, and sine (`sk_polyblep_osc_t`).
- **Filters & Resonators**: SVF, biquads, modal resonators, waveguides, and physical modeling primitives.
- **Analog / Physical Modeling**: Karplus-Strong pluck, brass/wind waveguides, metallic noise, formants, drums.
- **Spectral & Signal Analysis**: Radix-2 FFT (`sk_fft_radix2`), Hann window (`sk_hann_window`), and `Vpp / RMS / DC / f0` analysis (`sk_signal_stats`).

## Why I'd Use It

- **Drop-in single header**: just `#include "sk_dsp.h"` and link `-lm`.
- **Consistent math across projects**: eliminates copy-paste drift between synthesis engines, embedded DSP tools, and visualizers.
- **Real-time safe**: stack/struct-based primitives with zero hidden heap allocations in audio callbacks.

## Where octetta Uses It

- **sk3** (`src/vendor/sk_dsp/`): core synthesis & physical modeling DSP engine.
- **k-synth** (`sk_dsp.h`): sound synthesis and CLI audio rendering.
- **skope2** (`src/vendor/sk_dsp/`): FFT spectrum rendering and live `Vpp / RMS / DC / f0` measurements.

## Quick Example

```c
#include "sk_dsp.h"
#include <stdio.h>

int main(void) {
    float buf[1024];
    sk_polyblep_osc_t osc;
    sk_polyblep_osc_init(&osc, 48000.0f);
    sk_polyblep_osc_set_freq(&osc, 440.0f);
    osc.wave = SK_POLYBLEP_SINE;
    for (int i = 0; i < 1024; i++) buf[i] = sk_polyblep_osc_step(&osc);

    float vpp, rms, dc, f0;
    sk_signal_stats(buf, 1024, 1, 0, 1, 48000.0f, &vpp, &rms, &dc, &f0);
    printf("Vpp=%.3f RMS=%.3f f0=%.1fHz\n", vpp, rms, f0);
    return 0;
}
```

## Build & Test

```sh
make test
```

## Full Reference

See [REFERENCE.md](REFERENCE.md) for the complete architecture diagram and API reference.

## License

MIT — see [LICENSE](LICENSE).
