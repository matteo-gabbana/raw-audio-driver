#include <math.h>

#include <stdio.h>
#include <stdint.h>

#include "notes.h"

#define SAMPLE_RATE 44100
#define AMPLITUDE 25000 // interval [-32768, 32767], but these volumes may be too high

// ./build/main | aplay -f S16_LE -r 44100

void pause(int pause_samples, int silence) {

    for (int i=0; i<pause_samples; i++) {
        fwrite(&silence, sizeof (int16_t), 1, stdout);
    }
}

// extremely simple no-phase implementation
// can generate "pops" in case of a frequency change
// for the human ear it is less grainy than v3
void play_square_wave(int total_samples, double frequency) {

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
void play_sinusoidal_wave(int total_samples, double frequency) {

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
void play_standard_audio_output(int total_samples, double frequency) {

    uint32_t bit_phase = 0;
    uint32_t bit_phase_increment = (uint32_t) ((double) frequency / SAMPLE_RATE * 4294967296.0);

    for (int i=0; i<total_samples; i++) {

        uint32_t msb = bit_phase >> 31; // 0 = first half, 1 = second half
        int16_t sample = (msb == 0) ? AMPLITUDE : -AMPLITUDE;
        bit_phase += bit_phase_increment;

        fwrite(&sample, sizeof (int16_t), 1, stdout);
    }
}

int main(void) {

    double duration = 0.5; // seconds
    int total_samples = SAMPLE_RATE * duration;

    // double frequency = 0.0; // corresponds to do re mi fa sol la si...

    int pause_samples = (int) (SAMPLE_RATE * duration);
    int16_t silence = 0;

    // play_square_wave(total_samples, DO);

    // pause(pause_samples, silence);

    // play_sinusoidal_wave(total_samples, DO);

    // pause(pause_samples, silence);

    // play_standard_audio_output(total_samples, DO);

    double notes[7] = {DO, RE, MI, FA, SOL, LA, SI};
    for (int i=0; i<7; i++) {
        play_sinusoidal_wave(total_samples, notes[i]);
    }
    for (int i=5; i>=0; i--) {
        play_sinusoidal_wave(total_samples, notes[i]);
    }

    return 0;
}