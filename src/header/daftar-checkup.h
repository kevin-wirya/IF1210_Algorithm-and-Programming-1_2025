#ifndef DAFTAR_CHECKUP_H
#define DAFTAR_CHECKUP_H

#include "common.h"

/* Memasukkan data checkup dari User */
void daftarDataCheckup(ListDin *User, int id);

/* Melakukan validasi dan alokasi User setelah mengisikan data */
void checkup(Denah* peta, ListDin *users, User *current_user);

#endif