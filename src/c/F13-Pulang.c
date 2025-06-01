#include "common.h"

void pulangDok(Denah* peta, ListDin* users, ListStatObatPenyakit list_obat, ListStatPenyakit list_penyakit, ListStatObat namaobat, User** pasien) {
    if (pasien == NULL || *pasien == NULL) {
        printf("Kamu harus login terlebih dahulu.\n");
        return;
    }

    if (strcmp((**pasien).role, "pasien") != 0) {
        printf("Hey, kamu bukan pasien!\n");
        printf("Role anda: %s\n", (**pasien).role);
        return;
    }

    int pasien_id = (**pasien).id;
    int foundRow = -1, foundCol = -1;

    // Cari posisi pasien di dalam_ruangan (posisi depan antrian)
    for (int i = 0; i < peta->rows && foundRow == -1; i++) {
        for (int j = 0; j < peta->cols; j++) {
            Queue* ruang = &peta->dalam_ruangan[i][j];
            while(!isEmptyQueue(ruang) && ruang->head != NULL){
                if (ruang->head->value == pasien_id){
                    foundRow = i;
                    foundCol = j;
                    break;
                }
                else{
                    dequeue(ruang);
                }
                
            }
        }
    }

    if (foundRow == -1 || foundCol == -1) {
        printf("Kamu tidak sedang berada di ruangan manapun.\n");
        return;
    }

    Queue* ruang = &peta->dalam_ruangan[foundRow][foundCol];
    Queue* antre = &peta->antrian_ruangan[foundRow][foundCol];

    printf("Dokter sedang memeriksa keadaanmu...\n\n");

    if (strcmp((**pasien).riwayat_penyakit, "") == 0) {
        printf("Kamu belum menerima diagnosis apapun dari dokter, jangan buru-buru pulang!\n");
        return;
    }

    // Cari id penyakit pasien
    int idPenyakit = -1;
    for (int i = 0; i < list_penyakit.nEff; i++) {
        if (strcmp(list_penyakit.buffer[i].nama_penyakit, (**pasien).riwayat_penyakit) == 0) {
            idPenyakit = list_penyakit.buffer[i].id;
            break;
        }
    }
    if (idPenyakit == -1) {
        printf("Penyakit tidak ditemukan dalam data.\n");
        return;
    }

    // Ambil semua obat untuk penyakit pasien
    ObatPenyakit listObatPasien[100];
    int cnt = 0;
    for (int i = 0; i < list_obat.nEff; i++) {
        if (list_obat.buffer[i].penyakit_id == idPenyakit) {
            listObatPasien[cnt++] = list_obat.buffer[i];
        }
    }

    // Urutkan berdasarkan urutan_minum (bubble sort)
    for (int i = 0; i < cnt - 1; i++) {
        for (int j = 0; j < cnt - i - 1; j++) {
            if (listObatPasien[j].urutan_minum > listObatPasien[j + 1].urutan_minum) {
                ObatPenyakit tmp = listObatPasien[j];
                listObatPasien[j] = listObatPasien[j + 1];
                listObatPasien[j + 1] = tmp;
            }
        }
    }

    // Cek apakah pasien sudah minum semua obat
    if ((**pasien).perut.top + 1 < cnt) {
        printf("Masih ada obat yang belum kamu habiskan, minum semuanya dulu yukk!\n");
        return;
    }
    else if((**pasien).perut.top + 1 > cnt){
        printf("Anda meminum terlalu banyak obat, silahkan konsultasi kepada dokter terlebih dahulu.\n");
        return;
    }

    // Buat stack urutan obat yang benar
    Stack urutan_obat_benar;
    initStack(&urutan_obat_benar);
    for (int i = 0; i < cnt; i++) {
        push(&urutan_obat_benar, listObatPasien[i].obat_id);
    }

    // Cek urutan obat yang diminum
    boolean urutan_benar = compareStacksBottomToTop((**pasien).perut, urutan_obat_benar);

    if (!urutan_benar) {
        printf("Maaf, tapi kamu masih belum bisa pulang!\n\n");

        printf("Urutan peminuman obat yang diharapkan:\n");
        for (int i = 0; i < cnt; i++) {
            char cnama[50];
            if (!idObatToNamaObat(namaobat, listObatPasien[i].obat_id, cnama)) {
                strcpy(cnama, "Obat tidak ditemukan");
            }

            printf("%s", cnama);
            if (i < cnt - 1) printf(" -> ");
        }
        printf("\n");

        printf("Urutan obat yang kamu minum:\n");
        Stack perut_print = copyStack((**pasien).perut);
        while (!isEmptyStack(&perut_print)) {
            int obat_id = pop(&perut_print);
            char cnama[50];
            if (!idObatToNamaObat(namaobat, obat_id, cnama)) {
                strcpy(cnama, "Obat tidak ditemukan");
            }
            printf("%s", cnama);
            if (!isEmptyStack(&perut_print)) printf(" -> ");
        }
        printf("\n");

        printf("Silahkan kunjungi dokter untuk meminta penawar yang sesuai!\n");
        return;
    }

    // Jika sudah benar urutan dan lengkap, pasien diperbolehkan pulang
    printf("Selamat! Kamu sudah dinyatakan sembuh oleh dokter. Silahkan pulang dan semoga sehat selalu!\n");

    // Reset data pasien seperti baru daftar
    resetUserData(&users->buffer[findIndexById(*users, pasien_id)]);

    // Keluarkan pasien dari dalam_ruangan
    Node* temp = ruang->head;
    ruang->head = ruang->head->next;
    free(temp);

    // Geser pasien dari antrian_ruangan ke dalam_ruangan (posisi 0)
    if (!isEmptyQueue(antre)) {
        int next_pasien = dequeue2(antre);
        enqueue(ruang, next_pasien);
    }

    return;
}
