#include "common.h"

/* Help user */
void help(User** currentUser){
    printf("=========== HELP ===========\n\n");
    if(*currentUser == NULL){
        printf("Kamu belum login sebagai role apapun. Silahkan login terlebih dahulu.\n\n"
               "     1. LOGIN: Masuk ke dalam akun yang sudah terdaftar\n"
               "     2. REGISTER: Membuat akun baru\n\n");
    }

    printf("Footnote:\n"
           "     1. Untuk menggunakan aplikasi, silahkan masukkan nama fungsi yang terdaftar\n"
           "     2. Jangan lupa untuk memasukkan input yang valid\n");
}
