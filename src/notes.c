#include <string.h>

#include "notes.h"

double get_note_frequency(const char *note_name) {

    for (int i=0; i<NOTES_NUMBER; i++) {
        if (strcmp(note_name, NOTE_TABLE[i].name) == 0) {
            return NOTE_TABLE[i].frequency;
        }
    }

    return -1.0;
}