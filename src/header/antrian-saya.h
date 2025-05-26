#ifndef ANTRIAN_SAYA_H
#define ANTRIAN_SAYA_H

#include "common.h"

User* idDoktertoUser(ListDin list_user, int id);

void antrianPasien(Denah peta, User current_user, ListDin list_user);

#endif