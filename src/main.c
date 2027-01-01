#include <math.h>

#include <stdio.h>
#include <stdint.h>

#define SAMPLE_RATE 44100   // la
#define AMPLITUDE 20000      // interval [-32768, 32767], but these volumes may be too high
#define FREQUENCY 440       // hertz

// ./build/main | aplay -f S16_LE -r 44100

int main(void) {

    int duration = 2;       // seconds
    int total_samples = SAMPLE_RATE * duration;
    int period = SAMPLE_RATE / FREQUENCY;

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

    return 0;
}