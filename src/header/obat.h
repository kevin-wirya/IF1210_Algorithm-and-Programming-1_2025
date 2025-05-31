// liststat_obat.h
#ifndef LISTSTAT_OBAT_H
#define LISTSTAT_OBAT_H

#include "common.h"

#define MAX_OBAT 100  // sesuaikan dengan maksimal jumlah obat di file CSV

typedef struct {
    int obat_id;
    char nama_obat[100];
} Obat;

typedef struct {
    Obat buffer[MAX_OBAT];
    int nEff;
} ListStatObat;

void loadObat(const char* filename, ListStatObat* list_obat);

void printObat(ListStatObat* obatList);

int searchObatByID(ListStatObat list, int id);

boolean idObatToNamaObat(ListStatObat list_obat, int id, char *nama_obat);

#endif
