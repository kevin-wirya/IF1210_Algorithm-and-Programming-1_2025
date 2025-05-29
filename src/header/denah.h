#ifndef DENAH_H
#define DENAH_H

#include "common.h"

typedef struct {
    int** status_ruangan; //  [row][col] merupakan id dokter
    int* status_pasien; // val == 0 (bebas), 1(sudah di diagnosis), 2(dalam masa pengobatan)
    Queue** antrian_ruangan;
    Queue** dalam_ruangan;    
    Inventory inv;
    int kapasitas_ruangan;
    int kapasitas_antrian;
    int rows, cols;
    int maxrow,maxcol;
    int maxIDpasien;
    int capacitystatuspasien;
}Denah;

void createDenah(Denah *peta);

void lihatDenah(Denah *peta);

int banyakPasienDiRuangan(Denah peta, int rows, int cols);

void idDoktertoRuangan(int id_dokter, Denah peta, int *row, int *col);



void lihatRuangan(Denah *peta, char* tofind, ListDin users);

void ubahDenah(Denah *peta, User* currentuser);

void ubahKapasitas(Denah *peta, User* currentuser);

void pindahDokter(Denah *peta, User* currrentuser);

void ToInteger(int *row, int*col, char* tofind);

int cariUserDiAntrianRuangan(Denah peta, int id, int *row, int *col);

int cariUserDiDalamRuangan(Denah peta, int id, int *row, int *col);

void resizePeta(Denah *peta,int x, int y, int z);
#endif 