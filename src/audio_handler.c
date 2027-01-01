#include <math.h>

#include <stdio.h>
#include <stdint.h>

#include "audio_handler.h"

#define SAMPLE_RATE 44100
#define AMPLITUDE 25000 // interval [-32768, 32767], but these volumes may be too high

void pause(double duration) {

    int pause_samples = (int) (SAMPLE_RATE * duration);
    int16_t silence = 0;

    for (int i=0; i<pause_samples; i++) {
        fwrite(&silence, sizeof (int16_t), 1, stdout);
    }
}

// extremely simple no-phase implementation
// can generate "pops" in case of a frequency change
// for the human ear it is less grainy than v3
void play_square_wave(double frequency, double duration) {

    int total_samples = SAMPLE_RATE * duration;
    int period = SAMPLE_RATE / frequency;

    for (int i=0; i<total_samples; i++) {

        int16_t sample = 0; // 16 bits = 2 bytes

        if (i % period < ((int) period / 2)) {
            sample += AMPLITUDE;
        } else {
            sample -= AMPLITUDE;
        }

        fwrite(&sample, sizeof (int16_t), 1, stdout);
    }
}

// more precise with rational numbers
void play_sinusoidal_wave(double frequency, double duration) {

    int total_samples = SAMPLE_RATE * duration;
    double phase = 0.0;
    double phase_increment = (double) frequency / SAMPLE_RATE;

    for (int i=0; i<total_samples; i++) {

        // wave height [-1, 1]
        double sample_f = sin(phase * 2.0 * M_PI);
        int16_t sample = (int16_t) (sample_f * AMPLITUDE);

        phase += phase_increment;
        // after a whole period, restart
        if (phase >= 1.0) {
            phase -= 1.0;
        }

        fwrite(&sample, sizeof (int16_t), 1, stdout);
    }
}

// "under the hood" technique without using decimal numbers
// standard technique for embedded systems, it requires much fewer operations and computations (compared to v1)
// extremely more precise and continue, even in case of a frequency change
void play_standard_audio_output(double frequency, double duration) {

    int total_samples = SAMPLE_RATE * duration;
    uint32_t phase = 0;
    uint32_t phase_increment = (uint32_t) ((double) frequency / SAMPLE_RATE * 4294967296.0);

    for (int i=0; i<total_samples; i++) {

        uint32_t msb = phase >> 31; // 0 = first half, 1 = second half
        int16_t sample = (msb == 0) ? AMPLITUDE : -AMPLITUDE;
        phase += phase_increment;

        fwrite(&sample, sizeof (int16_t), 1, stdout);
    }
}