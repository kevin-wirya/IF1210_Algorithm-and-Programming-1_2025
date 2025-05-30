#include "common.h"

void parseline(char* line, char fields[][MAX_FIELD_LENGTH], int maxFields) {
    int fieldIndex = 0, charIndex = 0;
    int i = 0;

    while (line[i] != '\0') {
        if (line[i] == ';') {
            fields[fieldIndex][charIndex] = '\0';
            fieldIndex++;
            charIndex = 0;
            if (fieldIndex >= maxFields) break;
        } else if (line[i] == '\n' || line[i] == '\r') {
            break;
        } else {
            if (charIndex < MAX_FIELD_LENGTH - 1) {
                fields[fieldIndex][charIndex++] = line[i];
            }
        }
        i++;
    }

    fields[fieldIndex][charIndex] = '\0';

    // Kosongkan sisa field
    for (int j = fieldIndex + 1; j < maxFields; j++) {
        fields[j][0] = '\0';
    }
}
