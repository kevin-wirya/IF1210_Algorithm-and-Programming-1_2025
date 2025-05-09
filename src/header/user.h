#ifndef USER_H
#define USER_H

#include "common.h"

/* Memuat data pengguna dari file dan mengalokasikannya*/
void loadUsers(const char* filename, ListDin** users, int* userCount, int* capacity, Set* usernameSet);

/* Melakukan print terhadap List Dinamik saat ini sesuai banyak user*/
void printUsers(ListDin* users, int userCount);

#endif
