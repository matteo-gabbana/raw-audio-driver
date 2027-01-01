#include <stdio.h>
#include <stdint.h>

#define SAMPLE_RATE 44100   // la
#define AMPLITUDE 6000      // interval [-32768, 32767], but these frequences are dangerously high for our ears
#define FREQUENCY 440       // hertz

// ./build/main | aplay -f S16_LE -r 44100

int main(void) {

    int duration = 2;       // seconds
    int total_samples = SAMPLE_RATE * duration;
    int period = SAMPLE_RATE / FREQUENCY;

    for (int i=0; i<total_samples; i++) {

        int16_t sample = 0;     // 16 bits = 2 bytes

        if (i % period < ((int) period / 2)) {
            sample += AMPLITUDE;
        } else {
            sample -= AMPLITUDE;
        }

        fwrite(&sample, sizeof (int16_t), 1, stdout);
    }

    return 0;
}