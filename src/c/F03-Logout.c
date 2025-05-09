#include <stdio.h>
#include <string.h>
#include "logout.h"

void logout(User* currentUser) {
    // Cek apakah sedang login
    if (currentUser->username[0] != '\0') {
        printf("Sampai jumpa!\n");

        // Reset semua informasi user yang sedang login
        strcpy(currentUser->username, "");
        strcpy(currentUser->password, "");
        strcpy(currentUser->role, "");
    } else {
        // Gagal logout karena belum login
        printf("Logout gagal!\n");
        printf("Anda belum login, silahkan login terlebih dahulu sebelum melakukan logout\n");
    }
}
