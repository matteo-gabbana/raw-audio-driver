#include <math.h>

#include <stdio.h>
#include <stdint.h>

#define SAMPLE_RATE 44100 // la
#define AMPLITUDE 20000 // interval [-32768, 32767], but these volumes may be too high
#define FREQUENCY 440 // hertz

// ./build/main | aplay -f S16_LE -r 44100

int main(void) {

    int duration = 2; // seconds
    int total_samples = SAMPLE_RATE * duration;
    int period = SAMPLE_RATE / FREQUENCY;

    // extremely simple no-phase implementation
    for (int i=0; i<total_samples; i++) {

        int16_t sample = 0; // 16 bits = 2 bytes

        if (i % period < ((int) period / 2)) {
            sample += AMPLITUDE;
        } else {
            sample -= AMPLITUDE;
        }

        fwrite(&sample, sizeof (int16_t), 1, stdout);
    }

    // more precise with rational numbers
    double phase = 0.0;
    double phase_increment = (double) FREQUENCY / SAMPLE_RATE;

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

    // "under the hood" technique without using decimal numbers
    uint32_t bit_phase = 0;
    uint32_t bit_phase_increment = (uint32_t) ((double) FREQUENCY / SAMPLE_RATE * 4294967296.0);

    for (int i=0; i<total_samples; i++) {

        uint32_t msb = bit_phase >> 31; // 0 = first half, 1 = second half
        int16_t sample = (msb == 0) ? AMPLITUDE : -AMPLITUDE;
        bit_phase += bit_phase_increment;

        fwrite(&sample, sizeof (int16_t), 1, stdout);
    }

    return 0;
}