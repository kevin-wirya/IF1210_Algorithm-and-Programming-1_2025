#include "common.h"

static int extractNumbersFromString(char* line, int* outputArray, int maxOutput) {
    int count = 0;
    int i = 0;
    while (line[i] != '\0' && count < maxOutput) {
        while (line[i] == ' ' || line[i] == '\t') {
            i++;
        }

        if (line[i] == '\0') {
            break;
        }

        int start_num = i;
        while (line[i] != ' ' && line[i] != '\t' && line[i] != '\0') {
            i++;
        }
        char temp_char = line[i]; 
        line[i] = '\0'; 

        outputArray[count] = atoi(&line[start_num]);
        count++;

        line[i] = temp_char; 
    }
    return count;
}

User *findUserById(ListDin* users, int id) {
    for (int i = 0; i < users->nEff; i++) {
        if (users->buffer[i].id == id) {
            return &users->buffer[i]; 
        }
    }
    return NULL; 
}

void loadConfig(const char* filename, Denah* denah, ListDin* users) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Gagal membuka file %s\n", filename);
        return;
    }

    char line[256];
    int lineNum = 0;

    while (fgets(line, sizeof(line), file)) {
        lineNum++;
        line[strcspn(line, "\n")] = 0; // Hilangkan newline
        if (strlen(line) == 0) continue; // Skip line kosong

        if (lineNum == 1) {
            int temp[2];
            extractNumbersFromString(line, temp, 2);
            denah->rows = temp[0];
            denah->cols = temp[1];
            continue;
        }

        if (lineNum == 2) {
            int temp[2];
            extractNumbersFromString(line, temp, 2);
            denah->kapasitas_ruangan = temp[0];
            denah->kapasitas_antrian = temp[1];
            continue;
        }

        int ruangan_idx = lineNum - 3;
        if (ruangan_idx >= denah->rows * denah->cols) break;

        int row = ruangan_idx / denah->cols;
        int col = ruangan_idx % denah->cols;

        int angka[20];
        int count = extractNumbersFromString(line, angka, 20);

        clearQueue(&denah->dalam_ruangan[row][col]);
        clearQueue(&denah->antrian_ruangan[row][col]);

        if (count == 0) {
            denah->status_ruangan[row][col] = 0;
            continue;
        }

        int id_dokter = angka[0];
        denah->status_ruangan[row][col] = id_dokter;

        // Jika dokter tidak ada, pasien juga tidak ada
        if (id_dokter == 0) {
            continue;
        }

        // Jika pasien kosong (misal angka[1] == 0), jangan enqueue pasien
        if (count == 2 && angka[1] == 0) {
            continue;
        }

        for (int i = 1; i < count; i++) {
            if (angka[i] > 0) {
                if (i <= denah->kapasitas_ruangan) {
                    enqueue(&denah->dalam_ruangan[row][col], angka[i]);
                } else {
                    enqueue(&denah->antrian_ruangan[row][col], angka[i]);
                }
            }
        }
    }

    fclose(file);
}




