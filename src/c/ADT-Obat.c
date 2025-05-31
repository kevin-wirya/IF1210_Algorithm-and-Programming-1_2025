#include "common.h"

void loadObat(const char* filename, ListStatObat* obatList) {
    FILE* f = fopen(filename, "r");
    if (f == NULL) {
        printf("Gagal membuka file %s\n", filename);
        return;
    }

    char line[256];
    obatList->nEff = 0;

    // Lewati header
    fgets(line, sizeof(line), f);

    while (fgets(line, sizeof(line), f) != NULL && obatList->nEff < MAX_OBAT) {
        line[strcspn(line, "\n")] = 0;

        char fields[2][MAX_FIELD_LENGTH];
        parseline(line, fields, 2);

        obatList->buffer[obatList->nEff].obat_id = atoi(fields[0]);
        strcpy(obatList->buffer[obatList->nEff].nama_obat, fields[1]);

        obatList->nEff++;
    }

    fclose(f);
}

// Fungsi untuk mencetak daftar obat
void printObat(ListStatObat* obatList) {
    if (obatList->nEff == 0) {
        printf("Tidak ada obat yang tersimpan.\n");
        return;
    }

    for (int i = 0; i < obatList->nEff; i++) {
        Obat obat = obatList->buffer[i];
        printf("%d;%s\n", obat.obat_id, obat.nama_obat);
    }
}

/* Mencari suatu obat pada ListStatObat berdasarkan id */
int searchObatByID(ListStatObat list, int id) {
    for (int i = 0; i < list.nEff; i++) {
        if (list.buffer[i].obat_id == id) {
            return i; 
        }
    }
    return -1;
}

/* Mengeluarkan nama_obat sesuai id yang dimasukkan  */
boolean idObatToNamaObat(ListStatObat list_obat, int id, char *nama_obat){
    for (int i = 0; i < MAX_OBAT; ++i) {
        if (list_obat.buffer[i].obat_id == id){
            strcpy(nama_obat, list_obat.buffer[i].nama_obat);
            return TRUE;
        }
    }
    return FALSE;
}

