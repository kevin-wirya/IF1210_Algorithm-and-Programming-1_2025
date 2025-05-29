#ifndef LOAD_CONFIG_H
#define LOAD_CONFIG_H

#include "common.h"

#define MAX_NUMBER_PER_LINE 100

User* findUserById(ListDin* users, int id);

void loadConfig(const char* filename, Denah* peta, ListDin* users);

#endif