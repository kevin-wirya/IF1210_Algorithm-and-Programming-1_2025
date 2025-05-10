#include "common.h"

/* Help user */
void help(User** currentUser){
    printf("\n=========== HELP ===========\n\n");

    if(*currentUser == NULL){
        // Kasus 1: Belum login
        printf("Kamu belum login sebagai role apapun. Silahkan login terlebih dahulu.\n\n"
               "     1. LOGIN: Masuk ke dalam akun yang sudah terdaftar\n"
               "     2. REGISTER: Membuat akun baru\n");
    } else {
        // Kasus 2: Sudah login sebagai Dokter
        if (strcmp((*currentUser)->role, "dokter") == 0) {
            printf("Halo Dokter %s. Kamu memanggil command HELP. Kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n",
                   (*currentUser)->username);
            printf("     1. LOGOUT: Keluar dari akun yang sedang digunakan\n"
                   "     2. DIAGNOSIS: Melakukan diagnosis penyakit pasien berdasarkan kondisi tubuh pasien\n");
        } 
        // Kasus 3: Sudah login sebagai Pasien
        else if (strcmp((*currentUser)->role, "pasien") == 0) {
            printf("Selamat datang, %s. Kamu memanggil command HELP. Kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n",
                   (*currentUser)->username);
            printf("     1. LOGOUT: Keluar dari akun yang sedang digunakan\n"
                   "     2. DAFTAR_CHECKUP: Mendaftarkan diri untuk pemeriksaan dokter\n");
        } 
        // Kasus 4: Sudah login sebagai Manager
        else if (strcmp((*currentUser)->role, "manager") == 0) {
            printf("Halo Manager %s. Kenapa kamu memanggil command HELP? Kan kamu manager, tapi yasudahlah kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n",
                   (*currentUser)->username);
            printf("     1. LOGOUT: Keluar dari akun yang sedang digunakan\n"
                   "     2. TAMBAH_DOKTER: Mendaftarkan dokter baru ke sistem\n");
        }
    }

    // Footnote yang sama untuk semua kondisi
    printf("\nFootnote:\n"
           "     1. Untuk menggunakan aplikasi, silahkan masukkan nama fungsi yang terdaftar\n"
           "     2. Jangan lupa untuk memasukkan input yang valid\n");
}
