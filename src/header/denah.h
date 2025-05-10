#ifndef DENAH_H
#define DENAH_H

#include "common.h"

typedef struct {
    boolean status_ruangan[MAX_ROWS][MAX_COLS][MAX_ROWS]; // [0] status ruangan [1] id_dokter [2] banyak pasien [3++]id_pasien
    Queue antrian_ruangan[MAX_ROWS][MAX_COLS];
    int kapasitas, rows, cols;
}Denah;

void createDenah(Denah *peta);

void lihatDenah(Denah *peta);

void lihatRuangan(Denah *peta, char* tofind, ListDin users);

void ubahDenah(int row, int col, Denah *peta);

void pindahDokter(int awal, int akhir, Denah *peta);

void ubahKapasitas(Denah *peta, int newCap);


#endif 