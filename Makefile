CC ?= cc
CFLAGS ?= -O2 -Wall -Wextra -std=c11
LDFLAGS ?= -lm

.PHONY: test clean

test: dsp_test
	./dsp_test

dsp_test: examples/dsp_test.c sk_dsp.h
	$(CC) $(CFLAGS) -I. examples/dsp_test.c -o dsp_test $(LDFLAGS)

clean:
	rm -f dsp_test *.o *.out
