#include "common.h"

boolean idObatToNamaObat(ListStatObat list_obat, int id, char **nama_obat){
    for (int i = 0; i<MAX_OBAT; ++i){
        if (list_obat.buffer[i].obat_id == id){
            strcpy(*nama_obat, list_obat.buffer[i].nama_obat);
            return TRUE;
        }
    }
    return FALSE;
}

boolean isStackObatBenar(Stack perut, Stack obat_benar, int panjang_stack){
    for (int i = 0; i<panjang_stack; ++i){
        if (pop(&perut) != pop(&obat_benar)){
            return FALSE;
        }
    }
    return TRUE;
};

boolean isEqualSizeStack(Stack perut, Stack obat_benar){
    int cntperut = 0, cntbenar = 0;
    while(!isEmptyStack(&perut)){
        pop(&perut);
        cntperut++;
    }
    while(!isEmptyStack(&obat_benar)){
        pop(&obat_benar);
        cntbenar++;
    }
    return (cntperut == cntbenar);
}

Stack copyStack(Stack sumber){
    Stack s;
    initStack(&s);
    while (!isEmptyStack(&sumber)){
        push(&s, pop(&sumber));
    }
    return s;
}

void pulang(Denah* peta, ListDin* users, ListStatObatPenyakit list_obat, ListStatPenyakit list_penyakit, ListStatObat namaobat, User** pasien){
    if (pasien == NULL) {
        printf("Kamu harus login terlebih dahulu.\n");
        return;
    }

    if(strcmp((**pasien).role, "pasien") != 0) {
        printf("Hey, kamu bukan pasien!\n");
        printf("Role anda: %s", (*pasien)->role);
        return;
    }

    if (strcmp((**pasien).riwayat_penyakit, "") == 0){
        printf("Kamu belum didiagnosis dokter, jangan buru-buru pulang!\n");
        return;
    }

    Stack urutan_obat_benar;
    initStack(&urutan_obat_benar);

    int idPenyakit = -1;
    for (int i = 0; i < list_penyakit.nEff; i++) {
        if (strcmp(list_penyakit.buffer[i].nama_penyakit, (*pasien)->riwayat_penyakit) == 0) {
            idPenyakit = list_penyakit.buffer[i].id;
            break;
        }
    }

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

    for (int i = 0; i< cnt; ++i){
        push(&urutan_obat_benar, listObatPasien[i].obat_id);
    }

    if (!isEqualSizeStack(((**pasien).perut), urutan_obat_benar)){
        printf("Masih ada obat yang kamu belum habisin.\n");
        printf("Minum semua dlu yakk.\n");
        return;
    }

    if (isStackObatBenar(((**pasien).perut), urutan_obat_benar, cnt)){
        printf("Selamat, kamu dinyatakan telah sembuh oleh dokter.\n");
        printf("Silahkan pulang dan sehat selalu <3\n");
        int row = -1, col = -1;
        cariUserDiDalamRuangan(*peta, ((**pasien).id), &row, &col);
        Node *temporary =peta->dalam_ruangan[row-1][col-1].head;
        peta->dalam_ruangan[row-1][col-1].head = peta->dalam_ruangan[row-1][col-1].head->next; // pasien dikeluarkan dari antrian karena telah diobati
        free(temporary);
        return;
    }

    printf("Urutan obat yang seharusnya: \n");
    char *cnamaobat = malloc(50*sizeof(char));
    for (int i = 0; i< cnt; ++i){
        if (!idObatToNamaObat(namaobat, listObatPasien[i].obat_id, &cnamaobat)){
            printf("Obat tidak ditemukan\n");
            return;
        }
        printf("%s", cnamaobat);
        if (i != cnt-1){
            printf("-");
        }
    }
    printf("\n");

    Stack perut_pasien = copyStack((**pasien).perut);

    printf("Urutan obat yang Anda minum\n");
    while (!isEmptyStack(&perut_pasien)){
        if (!idObatToNamaObat(namaobat, pop(&perut_pasien), &cnamaobat)){
            printf("Obat tidak ditemukan\n");
            return;
        }
        printf("%s", cnamaobat);
        if (!isEmptyStack(&perut_pasien)){
            printf("-");
        }
    }
    printf("\n");
};