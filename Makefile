CC ?= cc
CFLAGS ?= -O2 -Wall -Wextra -std=c11
LDFLAGS ?= -lm

.PHONY: test examples clean

test: dsp_test dsp_math_tests dsp_grain_tests
	./dsp_test
	./dsp_math_tests
	./dsp_grain_tests

examples: drum_example pluck_example polyblep_example wind_brass_example grain_example

dsp_test: examples/dsp_test.c sk_dsp.h
	$(CC) $(CFLAGS) -I. examples/dsp_test.c -o dsp_test $(LDFLAGS)

dsp_math_tests: tests/dsp_math_tests.c sk_dsp.h
	$(CC) $(CFLAGS) -I. tests/dsp_math_tests.c -o dsp_math_tests $(LDFLAGS)

dsp_grain_tests: tests/dsp_grain_tests.c sk_dsp_grain.c sk_dsp_grain.h sk_dsp.h
	$(CC) $(CFLAGS) -I. tests/dsp_grain_tests.c sk_dsp_grain.c -o dsp_grain_tests $(LDFLAGS)

drum_example: examples/drum_example.c sk_dsp.h
	$(CC) $(CFLAGS) -I. examples/drum_example.c -o drum_example $(LDFLAGS)

pluck_example: examples/pluck_example.c sk_dsp.h
	$(CC) $(CFLAGS) -I. examples/pluck_example.c -o pluck_example $(LDFLAGS)

polyblep_example: examples/polyblep_example.c sk_dsp.h
	$(CC) $(CFLAGS) -I. examples/polyblep_example.c -o polyblep_example $(LDFLAGS)

wind_brass_example: examples/wind_brass_example.c sk_dsp.h
	$(CC) $(CFLAGS) -I. examples/wind_brass_example.c -o wind_brass_example $(LDFLAGS)

grain_example: examples/grain_example.c sk_dsp_grain.c sk_dsp_grain.h sk_dsp.h
	$(CC) $(CFLAGS) -I. examples/grain_example.c sk_dsp_grain.c -o grain_example $(LDFLAGS)

clean:
	rm -f dsp_test dsp_math_tests dsp_grain_tests drum_example pluck_example polyblep_example wind_brass_example grain_example *.o *.out *.wav
