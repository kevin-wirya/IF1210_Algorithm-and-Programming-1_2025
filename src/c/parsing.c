<<<<<<< HEAD
#include "common.h"

/* Melakukan parsing terhadap .csv agar dapat dioleh menjadi nilai masing-masing field*/
void parseline(char* line, char fields[][MAX_FIELD_LENGTH], int maxFields) {
    int fieldIndex = 0, charIndex = 0;
    for (int i = 0; line[i] != '\0' && fieldIndex < maxFields; i++) {
        if (line[i] == ';' || line[i] == '\n' || line[i] == ',') {
            fields[fieldIndex][charIndex] = '\0';
            fieldIndex++;
            charIndex = 0;
        } else {
            fields[fieldIndex][charIndex++] = line[i];
        }
    }
    fields[fieldIndex][charIndex] = '\0'; // Field terakhir
=======
#include "common.h"

/* Melakukan parsing terhadap .csv agar dapat dioleh menjadi nilai masing-masing field*/
void parseline(char* line, char fields[][MAX_FIELD_LENGTH], int maxFields) {
    int fieldIndex = 0, charIndex = 0;
    for (int i = 0; line[i] != '\0' && fieldIndex < maxFields; i++) {
        if (line[i] == ';' || line[i] == '\n') {
            fields[fieldIndex][charIndex] = '\0';
            fieldIndex++;
            charIndex = 0;
        } else {
            fields[fieldIndex][charIndex++] = line[i];
        }
    }
    fields[fieldIndex][charIndex] = '\0'; // Field terakhir
>>>>>>> main
}