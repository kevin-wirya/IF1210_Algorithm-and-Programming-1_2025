#include <stdio.h>
#include <string.h>
#include "common.h"

void logout(User* currentUser) {
    if (currentUser->username[0] != '\0') {
        printf("Sampai jumpa!\n");
        // Reset current user
        strcpy(currentUser->username, "");
        strcpy(currentUser->password, "");
        strcpy(currentUser->role, "");
    } else {
        printf("Logout gagal!\n");
        printf("Anda belum login, silahkan login terlebih dahulu sebelum melakukan logout\n");
    }
}
