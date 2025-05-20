<<<<<<< HEAD
#include "common.h"

void loadObatPenyakit(const char* path, ListStatObatPenyakit* obatPenyakitList) {
    FILE* fobatPenyakit = fopen(path, "r");
    if (fobatPenyakit == NULL) {
        printf("Gagal membuka file %s\n", path);
        return;
    }
    else{
        printf("Berhasil\n");
    }

    char line[256];
    obatPenyakitList->nEff = 0;

    fgets(line, sizeof(line), fobatPenyakit);

    while (fgets(line, sizeof(line), fobatPenyakit) != NULL) {
        line[strcspn(line, "\n")] = 0;

        char fields[3][MAX_FIELD_LENGTH];
        parseline(line, fields, 3);

        obatPenyakitList->buffer[obatPenyakitList->nEff].obat_id = atoi(fields[0]);
        obatPenyakitList->buffer[obatPenyakitList->nEff].penyakit_id = atoi(fields[1]);
        obatPenyakitList->buffer[obatPenyakitList->nEff].urutan_minum = atoi(fields[2]);

        obatPenyakitList->nEff++;
    }
    fclose(fobatPenyakit);
}

void printObatPenyakit(ListStatObatPenyakit* obatPenyakitList) {
    if (obatPenyakitList == NULL || obatPenyakitList->nEff == 0) {
        printf("Tidak ada obat yang tersimpan.\n");
        return;
    }

    ObatPenyakit obat_penyakit;
    for (int i = 0; i < obatPenyakitList->nEff; i++) {
        obat_penyakit = obatPenyakitList->buffer[i];
        printf("%d;%d;%d\n", obat_penyakit.obat_id, obat_penyakit.penyakit_id, obat_penyakit.urutan_minum);
    }
}


=======
#include "common.h"

void loadObatPenyakit(const char* filename, ListStatObatPenyakit* obatPenyakitList) {
    FILE* f = fopen(filename, "r");
    if (f == NULL) {
        printf("Gagal membuka file %s\n", filename);
        return;
    }

    char line[256];
    obatPenyakitList->nEff = 0;

    fgets(line, sizeof(line), f);

    while (fgets(line, sizeof(line), f) != NULL && obatPenyakitList->nEff < MAX_OBAT_PENYAKIT) {
        line[strcspn(line, "\n")] = 0;

        char fields[3][MAX_FIELD_LENGTH];
        parseline(line, fields, 3);

        obatPenyakitList->buffer[obatPenyakitList->nEff].obat_id = atoi(fields[0]);
        obatPenyakitList->buffer[obatPenyakitList->nEff].penyakit_id = atoi(fields[1]);
        obatPenyakitList->buffer[obatPenyakitList->nEff].urutan_minum = atoi(fields[2]);

        obatPenyakitList->nEff++;
    }
    fclose(f);
}

void printObatPenyakit(ListStatObatPenyakit* obatPenyakitList) {
    if (obatPenyakitList == NULL || obatPenyakitList->nEff == 0) {
        printf("Tidak ada obat yang tersimpan.\n");
        return;
    }

    for (int i = 0; i < obatPenyakitList->nEff; i++) {
        ObatPenyakit obat_penyakit = obatPenyakitList->buffer[i];
        printf("%d,%d,%d\n", obat_penyakit.obat_id, obat_penyakit.penyakit_id, obat_penyakit.urutan_minum);
    }
}


>>>>>>> main
