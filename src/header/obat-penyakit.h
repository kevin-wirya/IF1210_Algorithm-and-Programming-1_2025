<<<<<<< HEAD
#ifndef LISTSTAT_OBATPENYAKIT_H
#define LISTSTAT_OBATPENYAKIT_H

#include "common.h"

#define MAX_OBAT_PENYAKIT 100  // sesuaikan dengan maksimal jumlah relasi data onbat dan penyakit di file CSV

typedef struct {
    int obat_id;
    int penyakit_id;
    int urutan_minum;
} ObatPenyakit;

typedef struct {
    ObatPenyakit buffer[MAX_OBAT_PENYAKIT];
    int nEff;
} ListStatObatPenyakit;

void loadObatPenyakit(const char* path, ListStatObatPenyakit* obatPenyakitList);

void printObatPenyakit(ListStatObatPenyakit* obatPenyakitList);
#endif
=======
#ifndef LISTSTAT_OBATPENYAKIT_H
#define LISTSTAT_OBATPENYAKIT_H

#include "common.h"

#define MAX_OBAT_PENYAKIT 100  // sesuaikan dengan maksimal jumlah relasi data onbat dan penyakit di file CSV

typedef struct {
    int obat_id;
    int penyakit_id;
    int urutan_minum;
} ObatPenyakit;

typedef struct {
    ObatPenyakit buffer[MAX_OBAT_PENYAKIT];
    int nEff;
} ListStatObatPenyakit;

void loadObatPenyakit(const char* filename, ListStatObatPenyakit* obatPenyakitList);

void printObatPenyakit(ListStatObatPenyakit* obatPenyakitList);
#endif
>>>>>>> main
