#ifndef PULANG_H
#define PULANG_H

#include "common.h"

boolean idObatToNamaObat(ListStatObat list_obat, int id, char *nama_obat);

boolean isStackObatBenar(Stack perut, Stack obat_benar, int panjang_stack);

void pulangDok(Denah* peta, ListDin* users, ListStatObatPenyakit list_obat, ListStatPenyakit list_penyakit, ListStatObat namaobat, User** pasien);

#endif