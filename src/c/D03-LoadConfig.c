#include "common.h"

// I.S Suatu baris pada file .txt
// F.S output_array berisi angka yang diekstrak dari line, sedangkan max_output berisikan banyaknya angka
int extractNumbers(char* line, int* output_array, int max_output) {
    int count = 0;
    int i = 0;

    while (line[i] != '\0' && count < max_output) {
        while (line[i] == ' ') {
            i++;
        }
        if (line[i] == '\0') {
            break;
        }

        int start_num = i;
        // Berhenti saat menemukan spasi, tab, atau akhir string
        while (line[i] != ' ' && line[i] != '\0') {
            i++;
        }

        // Memotong string sementara agar bisa dikonversi ke integer dengan atoi
        char temp_char = line[i]; 
        line[i] = '\0'; 

        // Konversi dan simpan
        output_array[count] = atoi(&line[start_num]);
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

    // ================================== Baris 1: Ukuran denah ==========================================
    if (!fgets(line, sizeof(line), file)) {
        fclose(file);
        return;
    }
    int temp[2];
    extractNumbers(line, temp, 2);
    denah->rows = temp[0];
    denah->cols = temp[1];

    // ================================== Baris 2: Kapasitas Ruangan dan Antrian ==========================================
    if (!fgets(line, sizeof(line), file)) {
        fclose(file);
        return;
    }
    extractNumbers(line, temp, 2);
    denah->kapasitas_ruangan = temp[0];
    denah->kapasitas_antrian = temp[1];

    // ================================== Baris 3 s.d. (rows*cols) + 2: Detail Ruangan ==========================================
    for (int ruangan_idx = 0; ruangan_idx < denah->rows * denah->cols; ruangan_idx++) {
        if (!fgets(line, sizeof(line), file)) break;

        int row = ruangan_idx / denah->cols;
        int col = ruangan_idx % denah->cols;

        int angka[MAX_NUMBER_PER_LINE];
        int count = extractNumbers(line, angka, MAX_NUMBER_PER_LINE);

        clearQueue(&denah->dalam_ruangan[row][col]);
        clearQueue(&denah->antrian_ruangan[row][col]);

        if (count == 0) {
            denah->status_ruangan[row][col] = 0;
            continue;
        }

        int id_dokter = angka[0];
        denah->status_ruangan[row][col] = id_dokter;

        // Jika ruangan kosong atau id_dokter = 0 atau pasien antrian 0, skip isi antrian/dalam ruangan
        if (id_dokter == 0 || (count == 2 && angka[1] == 0)) {
            continue;
        }

        int pasien_terisi = 0;

        // Mulai dari indeks 1 karena indeks 0 adalah id dokter
        for (int i = 1; i < count; i++) {
            if (angka[i] > 0) {
                if (pasien_terisi < denah->kapasitas_ruangan) {
                    enqueue(&denah->dalam_ruangan[row][col], angka[i]);
                } else {
                    enqueue(&denah->antrian_ruangan[row][col], angka[i]);
                }
                pasien_terisi++;
            }
        }
    }

    // ================================== Inventory ==========================================
    if (fgets(line, sizeof(line), file)) {
        int banyak_pasien_punya_obat = 0;
        int parse_success = extractNumbers(line, &banyak_pasien_punya_obat, 1);
        if (parse_success == 0) banyak_pasien_punya_obat = 0;

        for (int i = 0; i < banyak_pasien_punya_obat; i++) {
            if (!fgets(line, sizeof(line), file)) break;

            int data[MAX_NUMBER_PER_LINE];
            int count = extractNumbers(line, data, MAX_NUMBER_PER_LINE);
            if (count < 2) continue; // minimal ada ID pasien dan 1 obat

            int id_pasien = data[0];
            User* u = findUserById(users, id_pasien);
            if (u == NULL) {
                printf("User dengan ID %d tidak ditemukan saat load inventory.\nSilakan cek file config.txt mu", id_pasien);
                continue;
            }

            // Clear inventory lama
            if (u->inventory.arr != NULL) {
                for (int k = 0; k < u->inventory.actualCapacity; k++) {
                    clearQueue(&u->inventory.arr[k]);
                }
                free(u->inventory.arr);
                u->inventory.arr = NULL;
                u->inventory.actualCapacity = 0;
            }

            // Alloc inventory baru
            u->inventory.arr = malloc((count - 1) * sizeof(Queue));
            if (u->inventory.arr == NULL) {
                printf("Gagal alokasi memori inventory untuk user %d\n", id_pasien);
                continue;
            }
            u->inventory.actualCapacity = count - 1;

            // Isi inventory
            for (int j = 1; j < count; j++) {
                initqueue(&u->inventory.arr[j - 1]);
                enqueue(&u->inventory.arr[j - 1], data[j]);
            }
        }
    }

    // ================================== Perut ==========================================
    if (fgets(line, sizeof(line), file)) {
        int banyak_pasien_perut_terisi = 0;
        int parse_success = extractNumbers(line, &banyak_pasien_perut_terisi, 1);
        if (parse_success == 0) banyak_pasien_perut_terisi = 0;

        for (int i = 0; i < banyak_pasien_perut_terisi; i++) {
            if (!fgets(line, sizeof(line), file)) break;

            int data[MAX_NUMBER_PER_LINE];
            int count = extractNumbers(line, data, MAX_NUMBER_PER_LINE);
            if (count <= 1) continue;

            int id_pasien = data[0];
            User* u = findUserById(users, id_pasien);
            if (u == NULL) {
                printf("User dengan ID %d tidak ditemukan saat load stack perut.\nSilakan cek file config.txt mu", id_pasien);
                continue;
            }

            initstack(&u->perut);

            // Push dari data[1] sampai data[count - 1]
            for (int j = 1; j < count; j++) {
                push(&u->perut, data[j]);
            }
        }
    }

    fclose(file);
}






