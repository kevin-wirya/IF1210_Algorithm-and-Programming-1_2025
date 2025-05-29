#ifndef REGISTER_H
#define REGISTER_H

#include "common.h"

/* Registrasi pasien */
void registerPasien(ListDin* users, int *userCount, int* capacity, Set *usernameSet, User** current_user);

#endif
