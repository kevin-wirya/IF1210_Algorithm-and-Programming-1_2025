#ifndef ANTRIAN_SAYA_H
#define ANTRIAN_SAYA_H

#include "common.h"

User* idDoktertoUser(ListDin list_user, int id);

void antrianPasien(Denah peta, ListDin list_use, User** current_user);

#endif