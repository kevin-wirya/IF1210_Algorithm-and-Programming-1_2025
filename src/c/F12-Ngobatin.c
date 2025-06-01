#include "common.h"

/* Melakukan pengobatan pada pasien paling depan dalam ruangan dan memberikannya obat yang harus diminum */
void ngobatin(Denah *peta, ListDin* users, ListStatObatPenyakit list_obat,
              ListStatPenyakit list_penyakit, ListStatObat namaobat, User** currentuser) {
    if ((*currentuser) == NULL) {
        printf("Login terlebih dahulu!\n");
        return;
    }

    if (strcmp((*currentuser)->role, "dokter") != 0) {
        printf("Pengobatan hanya bisa dilakukan oleh dokter!\n");
        return;
    }

    int row = -1, col = -1;
    for (int i = 0; i < peta->rows; ++i) {
        for (int j = 0; j < peta->cols; ++j) {
            if (peta->status_ruangan[i][j] == (*currentuser)->id) {
                row = i;
                col = j;
                break;
            }
        }
        if (row != -1) break;
    }

    if (row == -1 || col == -1) {
        printf("Dok, kamu belum berada di ruangan manapun! Silakan masuk ke ruangan terlebih dahulu.\n");
        return;
    }

    if (banyakPasienDiRuangan(*peta, row, col) == 0) {
        printf("Ruangan kosong. Tidak ada pasien untuk diobati\n");
        return;
    }

    int idPasien = peta->dalam_ruangan[row][col].head->value;
    int idxUser = -1;
    for (int i = 0; i < users->nEff; i++) {
        if (users->buffer[i].id == idPasien) {
            idxUser = i;
            break;
        }
    }

    if (idxUser == -1) {
        printf("Pasien tidak ditemukan dalam daftar pengguna.\n");
        return;
    }

    User* pasien = &users->buffer[idxUser];

    if (strcmp(pasien->riwayat_penyakit, "") == 0) {
        printf("Pasien belum memiliki riwayat penyakit.\n");
        return;
    }

    if (peta->status_pasien[idPasien - 1] == 2) {
        printf("Pasien sedang melalui proses pengobatan\n");
        return;
    }

    // Cari ID penyakit
    int idPenyakit = -1;
    for (int i = 0; i < list_penyakit.nEff; i++) {
        if (strcmp(list_penyakit.buffer[i].nama_penyakit, pasien->riwayat_penyakit) == 0) {
            idPenyakit = list_penyakit.buffer[i].id;
            break;
        }
    }

    if (idPenyakit == -1) {
        printf("Penyakit tidak dikenali.\n");
        return;
    }

    printf("Dokter sedang mengobati pasien %s!\n", pasien->username);
    printf("Pasien memiliki penyakit %s\n", pasien->riwayat_penyakit);
    printf("Obat yang harus diberikan:\n");

    // Ambil pointer ke inventory pasien (Queue pertama)
    Queue* inv = &pasien->inventory.arr[0];
    clearQueue(inv); // Kosongkan dulu inventory-nya
    printQueue(*pasien->inventory.arr);

    // Cari semua obat untuk penyakit ini
    ObatPenyakit listObatPasien[100];
    int cnt = 0;
    for (int i = 0; i < list_obat.nEff; i++) {
        if (list_obat.buffer[i].penyakit_id == idPenyakit) {
            listObatPasien[cnt++] = list_obat.buffer[i];
        }
    }

    // Urutkan berdasarkan urutan_minum
    for (int i = 0; i < cnt - 1; i++) {
        for (int j = 0; j < cnt - i - 1; j++) {
            if (listObatPasien[j].urutan_minum > listObatPasien[j+1].urutan_minum) {
                ObatPenyakit temp = listObatPasien[j];
                listObatPasien[j] = listObatPasien[j+1];
                listObatPasien[j+1] = temp;
            }
        }
    }

    for (int i = 0; i < cnt; i++) {
        int idObat = listObatPasien[i].obat_id;
        enqueue(inv, idObat);

        // Cetak nama obatnya
        for (int j = 0; j < namaobat.nEff; j++) {
            if (namaobat.buffer[j].obat_id == idObat) {
                printf("%d. %s\n", i+1, namaobat.buffer[j].nama_obat);
                break;
            }
        }
    }

    // Tandai pasien dalam proses pengobatan
    peta->status_pasien[idPasien - 1] = 2;
}

