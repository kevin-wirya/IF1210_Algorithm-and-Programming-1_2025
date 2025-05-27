#include "common.h"

static int extractNumbersFromString(char* line, int* outputArray, int maxOutput) {
    int count = 0;
    int i = 0;
    while (line[i] != '\0' && count < maxOutput) {
        // Skip leading spaces
        while (line[i] == ' ' || line[i] == '\t') {
            i++;
        }
        // If end of line, break
        if (line[i] == '\0') {
            break;
        }

        // Find the end of the current number
        int start_num = i;
        while (line[i] != ' ' && line[i] != '\t' && line[i] != '\0') {
            i++;
        }
        // Null-terminate the number string for atoi
        char temp_char = line[i]; // Save character at current position
        line[i] = '\0'; // Temporarily null-terminate

        outputArray[count] = atoi(&line[start_num]);
        count++;

        line[i] = temp_char; // Restore the character
    }
    return count;
}

void loadConfig(const char* filename, Denah* denah_rumah_sakit, ListDin* users) {
    FILE* file = fopen(filename, "r");

    char line[MAX_LINE_LENGTH];
    int lineNum = 0;
    int extracted_numbers[50]; // Array untuk menyimpan angka yang diekstrak dari baris
    int num_extracted_numbers;

    while (fgets(line, sizeof(line), file) != NULL) {
        lineNum++;
        line[strcspn(line, "\n")] = '\0'; // Hapus karakter newline

        if (strlen(line) == 0) { // Lewati baris kosong
            continue;
        }

        num_extracted_numbers = extractNumbersFromString(line, extracted_numbers, 500);

        if (lineNum == 1) { // Baris pertama: ukuran denah (rows cols) [cite: 352]
            if (num_extracted_numbers >= 2) {
                denah_rumah_sakit->rows = extracted_numbers[0]; // Rows [cite: 352]
                denah_rumah_sakit->cols = extracted_numbers[1]; // Cols [cite: 352]
            }
        } 
    }
    fclose(file);
}
