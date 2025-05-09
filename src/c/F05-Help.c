#include "common.h"

/* Help user */
void help(User** currentUser){
    printf("=========== HELP ===========\n\n");

    if(*currentUser == NULL){
        // Kasus 1: Belum login
        printf("Kamu belum login sebagai role apapun. Silahkan login terlebih dahulu.\n\n"
               "LOGIN: Masuk ke dalam akun yang sudah terdaftar\n"
               "REGISTER: Membuat akun baru\n\n");
    } else {
        // Kasus 2: Sudah login sebagai Dokter
        if (strcmp((*currentUser)->role, "Dokter") == 0) {
            printf("Halo Dokter %s. Kamu memanggil command HELP. Kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n",
                   (*currentUser)->username);
            printf("LOGOUT: Keluar dari akun yang sedang digunakan\n"
                   "DIAGNOSIS: Melakukan diagnosis penyakit pasien berdasarkan kondisi tubuh pasien\n");
        } 
        // Kasus 3: Sudah login sebagai Pasien
        else if (strcmp((*currentUser)->role, "Pasien") == 0) {
            printf("Selamat datang, %s. Kamu memanggil command HELP. Kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n",
                   (*currentUser)->username);
            printf("LOGOUT: Keluar dari akun yang sedang digunakan\n"
                   "DAFTAR_CHECKUP: Mendaftarkan diri untuk pemeriksaan dokter\n");
        } 
        // Kasus 4: Sudah login sebagai Manager
        else if (strcmp((*currentUser)->role, "Manager") == 0) {
            printf("Halo Manager %s. Kenapa kamu memanggil command HELP? Kan kamu manager, tapi yasudahlah kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n",
                   (*currentUser)->username);
            printf("LOGOUT: Keluar dari akun yang sedang digunakan\n"
                   "TAMBAH_DOKTER: Mendaftarkan dokter baru ke sistem\n");
        }
    }

    // Footnote yang sama untuk semua kondisi
    printf("\nFootnote:\n"
           "Untuk menggunakan aplikasi, silahkan masukkan nama fungsi yang terdaftar\n"
           "Jangan lupa untuk memasukkan input yang valid\n");
}
