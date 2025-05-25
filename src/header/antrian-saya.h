#ifndef ANTRIAN_SAYA_H
#define ANTRIAN_SAYA_H

#include "common.h"

int cariUserDiQueueRS(Denah peta, User current_user, int *row, int *col);


User* idDoktertoUser(ListDin list_user, int id);

void antrianPasien(Denah peta, User current_user, ListDin list_user);

#endif