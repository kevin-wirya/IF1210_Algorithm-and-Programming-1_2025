#ifndef DENAH_H
#define DENAH_H

#include "common.h"

typedef struct {
    int*** status_ruangan; //  [0] id_dokter [1] banyak pasien [2++]id_pasien
    Queue** antrian_ruangan;
    int kapasitas, rows, cols, curdynamicsize;
}Denah;

void createDenah(Denah *peta);

void lihatDenah(Denah *peta);

void lihatRuangan(Denah *peta, char* tofind, ListDin users);

void ubahDenah(Denah *peta, User* currentuser);

void ubahKapasitas(Denah *peta, int newCap);

void pindahDokter(Denah *peta, User* currrentuser);

void ToInteger(int *row, int*col, char* tofind);

#endif 