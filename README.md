# FSK-modulation-on-DSP-C6713

FSK modulator in C, validated against a MATLAB reference, with a standard and an optimised version.

## Versions

- `FSK`: one sample computed per loop iteration.
- `FSK_opt`: loop unrolled by 4, `1/Fe` precomputed.

## Files

- `code.c`: modulation, timing and verification
- `fsk_signal.h`: reference signal `sig_ref` generated with MATLAB
- `C6713.cmd`: linker command file (memory map)

## Method

Timer 0 measures the execution time of each version. Each output sample is compared with the MATLAB reference (tolerance 0.0001).

The C6713 internal timer clock is the CPU clock divided by 4, so the values read are timer ticks.


## How to run

1. Create a C6713 project in Code Composer Studio.
1. Add `main.c`, `fsk_signal.h` and `C6713.cmd`.
1. Build, load on the board and read the console output.
