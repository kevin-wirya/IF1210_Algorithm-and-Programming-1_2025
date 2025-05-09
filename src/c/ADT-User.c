#include "common.h"

#define INITIAL_CAPACITY 10 // Kapasitas awal yang akan dialokasikan ke ListDin

/* Melakukan parsing terhadap .csv agar dapat dioleh menjadi nilai masing-masing field*/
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
    fields[fieldIndex][charIndex] = '\0'; // Field terakhir
}

/* Memuat data pengguna dari file dan mengalokasikannya*/
void loadUsers(const char* filename, ListDin* users, int* userCount, int* capacity, Set* usernameSet) {
    FILE* file = fopen(filename, "r");

    // Pesan kesalahan yang ditampilkan jika file tidak ada
    if (!file) {
        printf("Gagal membuka file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    *userCount = 0;
    *capacity = INITIAL_CAPACITY;
    users->buffer = malloc(sizeof(User) * (*capacity)); // Alokasi buffer untuk ListDin users

    char line[MAX_LINE_LENGTH];
   
    while (fgets(line, sizeof(line), file)) {
         // Cek dan expand kapasitas jika perlu
        if (*userCount >= *capacity) {
            *capacity *= 2; // Capacity diperbesar 2 kali lipat
            users->buffer = realloc(users->buffer, sizeof(User) * (*capacity));
        }

        char fields[20][MAX_FIELD_LENGTH];
        parseline(line, fields, 20);

        User user;
        user.id = atoi(fields[0]);
        strcpy(user.username, fields[1]);
        strcpy(user.password, fields[2]);
        strcpy(user.role, fields[3]);
        strcpy(user.riwayat_penyakit, fields[4]);
        user.suhu_tubuh = atof(fields[5]);
        user.tekanan_darah_sistolik = atoi(fields[6]);
        user.tekanan_darah_diastolik = atoi(fields[7]);
        user.detak_jantung = atoi(fields[8]);
        user.saturasi_oksigen = atof(fields[9]);
        user.kadar_gula_darah = atoi(fields[10]);
        user.berat_badan = atof(fields[11]);
        user.tinggi_badan = atoi(fields[12]);
        user.kadar_kolesterol = atoi(fields[13]);
        user.kadar_kolesterol_ldl = atoi(fields[14]);
        user.trombosit = atoi(fields[15]);

        users->buffer[*userCount] = user;
        addToSet(usernameSet, user.username);
        (*userCount)++;
    }

    fclose(file);
    users->nEff = *userCount;
}

/* Melakukan print terhadap List Dinamik saat ini sesuai banyak user*/
void printUsers(ListDin* users, int userCount) {
    for (int i = 1; i < userCount; i++) {
        User user = users->buffer[i];
        printf("%d,%s,%s,%s,%s,%.1f,%d,%d,%d,%.1f,%d,%.1f,%d,%d,%d,%d\n",
               user.id,
               user.username,
               user.password,
               user.role,
               user.riwayat_penyakit,
               user.suhu_tubuh,
               user.tekanan_darah_sistolik,
               user.tekanan_darah_diastolik,
               user.detak_jantung,
               user.saturasi_oksigen,
               user.kadar_gula_darah,
               user.berat_badan,
               user.tinggi_badan,
               user.kadar_kolesterol,
               user.kadar_kolesterol_ldl,
               user.trombosit);
    }
}

