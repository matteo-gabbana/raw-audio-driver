#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "audio_handler.h"

static void print_menu(void) {

    fprintf(stderr, "\n\n=====================================================\n");
    fprintf(stderr, "                PRO SAMPLER EXTREME\n");
    fprintf(stderr, "=====================================================");
    fprintf(stderr, "\nV1: square wave, V2: sinusoidal wave, V3: standard audio output\n");
    fprintf(stderr, "\nuse the command {V[1, 2, 3] note_duration [note1] ... [note10]} to play a melody");
    fprintf(stderr, "\nnotes = DO, RE, MI, FA, SOL, LA, SI");
    fprintf(stderr, "\nnote duration must be between 0.1 and 5 seconds!");
    fprintf(stderr, "\nexit: quit the sampler\n\n");
}

int main(void) {

    int quit = 0;
    int unvalid_command = 0;

    char buffer[64];
    char version[5];
    double duration;
    char notes[10][4];

    while (quit == 0) {

        print_menu();

        if (unvalid_command != 0) {
            fprintf(stderr, "Unvalid command!\n");
            unvalid_command = 0;
        }

        fprintf(stderr, "> "); 
        fflush(stderr);

        if (fgets(buffer, sizeof (buffer), stdin) != NULL) {

            int args = sscanf(buffer, "%4s %lf %3s %3s %3s %3s %3s %3s %3s %3s %3s %3s", 
                            version, &duration, 
                            notes[0], notes[1], notes[2], notes[3], notes[4], notes[5], notes[6], notes[7], notes[8], notes[9]);

            if (args == 1) {

                if (strcmp(version, "exit") == 0) {
                    quit = 1;
                    continue;
                }
                unvalid_command = 1;
                continue;
            }

            if (args >= 3) {

                if (duration < 0.1 || duration > 5.0) {
                    unvalid_command = 1;
                    continue;
                }

                int notes_number = args - 2; // args - version - duration

                int appears_unvalid_note = 0;
                for (int i=0; i<notes_number && appears_unvalid_note == 0; i++) {
                    double frequency = get_note_frequency(notes[i]);
                    if (frequency < 0) {
                        fprintf(stderr, "Unvalid note: %s\n", notes[i]);
                        appears_unvalid_note++;
                    }
                }

                if (appears_unvalid_note == 0) {

                    if (strcmp(version, "V1") == 0) {
                        for (int i=0; i<notes_number; i++) {
                            double frequency = get_note_frequency(notes[i]);
                            play_square_wave(frequency, duration);
                        }

                    } else if (strcmp(version, "V2") == 0) {
                        for (int i=0; i<notes_number; i++) {
                            double frequency = get_note_frequency(notes[i]);
                            play_sinusoidal_wave(frequency, duration);
                        }

                    } else if (strcmp(version, "V3") == 0) {
                        for (int i=0; i<notes_number; i++) {
                            double frequency = get_note_frequency(notes[i]);
                            play_standard_audio_output(frequency, duration);
                        }
                    }
                    fflush(stdout);
                    continue;
                }
                continue;
            }
            unvalid_command = 1;
        } else {
            quit = 1;
        }
    }

    return 0;
}