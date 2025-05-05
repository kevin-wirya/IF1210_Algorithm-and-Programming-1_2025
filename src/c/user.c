#include "common.h"

void parseline(char* line, char fields[][MAX_FIELD_LENGTH], int maxFields) {
    int fieldIndex = 0, charIndex = 0;
    for (int i = 0; line[i] != '\0' && fieldIndex < maxFields; i++) {
        if (line[i] == ',' || line[i] == '\n') {
            fields[fieldIndex][charIndex] = '\0';
            fieldIndex++;
            charIndex = 0;
        } else {
            fields[fieldIndex][charIndex++] = line[i];
        }
    }
    fields[fieldIndex][charIndex] = '\0'; // field terakhir
}

void loadUsers(const char* filename, User users[], int* userCount) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Gagal membuka file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    *userCount = 0;

    while (fgets(line, sizeof(line), file)) {
        if (*userCount >= MAX_USERS) break;

        char fields[20][MAX_FIELD_LENGTH];
        parseline(line, fields, 20);

        int idx = *userCount;
        users[idx].id = atoi(fields[0]);
        strcpy(users[idx].username, fields[1]);
        strcpy(users[idx].password, fields[2]);
        strcpy(users[idx].role, fields[3]);
        strcpy(users[idx].riwayat_penyakit, fields[4]);
        users[idx].suhu_tubuh = atof(fields[5]);
        users[idx].tekanan_darah_sistolik = atoi(fields[6]);
        users[idx].tekanan_darah_diastolik = atoi(fields[7]);
        users[idx].detak_jantung = atoi(fields[8]);
        users[idx].saturasi_oksigen = atof(fields[9]);
        users[idx].kadar_gula_darah = atoi(fields[10]);
        users[idx].berat_badan = atof(fields[11]);
        users[idx].tinggi_badan = atoi(fields[12]);
        users[idx].kadar_kolesterol = atoi(fields[13]);
        users[idx].kadar_kolesterol_ldl = atoi(fields[14]);
        users[idx].trombosit = atoi(fields[15]);

        (*userCount)++;
    }

    fclose(file);
}
