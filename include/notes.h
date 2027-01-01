#ifndef NOTES_H
#define NOTES_H

typedef struct {
    const char *name;
    double frequency;
} Note;

static const Note NOTE_TABLE[] = {
    {"DO",  261.63},
    {"RE",  293.66},
    {"MI",  329.63},
    {"FA",  349.23},
    {"SOL", 392.00},
    {"LA",  440.00},
    {"SI",  493.88}
};

static const int NOTES_NUMBER = sizeof (NOTE_TABLE) / sizeof (NOTE_TABLE[0]);

double get_note_frequency(const char *note_name);

#endif