#ifndef F08_SEARCHUSER_H
#define F08_SEARCHUSER_H

#include "common.h"

void cariUser(ListDin* users, User* currentUser);
void cariPasien(ListDin* users, User* currentUser);
void cariDokter(ListDin* users, User* currentUser);
void printHeaderUser();
void printHeaderPasien();
int OnlyManager(User* current_user);
#endif
