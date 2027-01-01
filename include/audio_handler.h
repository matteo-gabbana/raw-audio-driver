#ifndef AUDIO_HANDLER_H
#define AUDIO_HANDLER_H

#include "notes.h"

#define SAMPLE_RATE 44100
#define AMPLITUDE 10000 // interval [-32768, 32767], but these volumes may be too high

void pause(double duration);

void play_square_wave(double frequency, double duration);

void play_sinusoidal_wave(double frequency, double duration);

void play_standard_audio_output(double frequency, double duration);

#endif