#ifndef TAMBAHDOKTER_H
#define TAMBAHDOKTER_H
#include "common.h"

void tambahDokter(ListDin* users, int *userCount, int* capacity, Set *usernameSet,User* currentuser);

void assignDokter(Denah* peta, ListDin* users, User* currentuser);

int findIdByName(ListDin* users, char* tofind);

#endif