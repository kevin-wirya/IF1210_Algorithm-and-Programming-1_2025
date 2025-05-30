#ifndef F08_SEARCHUSER_H
#define F08_SEARCHUSER_H

#include "common.h"

/* Mencari User */
void cariUser(ListDin* users, User* currentUser);

/* Mencari Pasien */
void cariPasien(ListDin* users, User* currentUser);

/* Mencari Dokter */
void cariDokter(ListDin* users, User* currentUser);

void printHeaderUser();

void printHeaderPasien();

/* Fitur hanya bisa diakses oleh Manager*/
int OnlyManager(User* current_user);

#endif
