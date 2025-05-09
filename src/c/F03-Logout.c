#include "common.h"

/* Log out user */
void logout(User** currentUser) {
    if (*currentUser == NULL) {
        printf("Logout gagal!\n");
        printf("Anda belum login, silahkan login terlebih dahulu sebelum melakukan logout.\n");
    } else {
        printf("Sampai jumpa, %s!\n", (*currentUser)->username);
        *currentUser = NULL;
    }
}
