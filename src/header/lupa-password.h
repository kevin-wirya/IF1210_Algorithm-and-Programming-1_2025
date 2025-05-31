#ifndef LUPAPASSWORD_H
#define LUPAPASSWORD_H

#include "common.h"

/* Kompresi data dengan RLE */
void runLengthEncoding(char username[], char **hasil);

/* Lupa password */
int lupaPassword(ListDin users, int userCount, User** current_user);
   
#endif