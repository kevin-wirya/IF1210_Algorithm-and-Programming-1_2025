#ifndef DAFTAR_CHECKUP_H
#define DAFTAR_CHECKUP_H

#include "common.h"

boolean validasi(float input, float batas_bawah, float batas_atas);

void daftarDataCheckup(ListDin *User, int id);

boolean isRuanganPenuh(Denah peta, int row, int col);

// void printRuanganKosong(Denah peta, ListDin *users, int *count, int *arr_id_dokter);

void checkup(Denah peta, ListDin *users, User *current_user);

#endif