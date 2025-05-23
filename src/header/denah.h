#ifndef DENAH_H
#define DENAH_H

#include "common.h"

typedef struct {
    int*** status_ruangan; //  [0] id_dokter [1] Banyak pasien [1++]id_pasien
    Queue** antrian_ruangan;
    int kapasitas, rows, cols;
    int maxrow,maxcol,maxcap;
}Denah;

void createDenah(Denah *peta);

void lihatDenah(Denah *peta);

int banyakPasienDiRuangan(Denah peta, int rows, int cols, int z);

void idDoktertoRuangan(int id_dokter, Denah peta, int *row, int *col);

void lihatRuangan(Denah *peta, char* tofind, ListDin users);

void ubahDenah(Denah *peta, User* currentuser);

void ubahKapasitas(Denah *peta, User* currentuser);

void pindahDokter(Denah *peta, User* currrentuser);

void ToInteger(int *row, int*col, char* tofind);

int cariUserDiQueue(Denah peta, int id);

void resizePeta(Denah *peta,int x, int y, int z);
#endif 