CC ?= cc
CFLAGS ?= -O2 -Wall -Wextra -std=c11
LDFLAGS ?= -lm

.PHONY: test clean

test: dsp_test dsp_math_tests
	./dsp_test
	./dsp_math_tests

dsp_test: examples/dsp_test.c sk_dsp.h
	$(CC) $(CFLAGS) -I. examples/dsp_test.c -o dsp_test $(LDFLAGS)

dsp_math_tests: tests/dsp_math_tests.c sk_dsp.h
	$(CC) $(CFLAGS) -I. tests/dsp_math_tests.c -o dsp_math_tests $(LDFLAGS)

clean:
	rm -f dsp_test dsp_math_tests *.o *.out
