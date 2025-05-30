#include "common.h"

/* Help user */
void help(User** currentUser){
    printf("\n==================== HELP ====================\n\n");

    if(*currentUser == NULL){
        // Kasus 1: Belum login
        printf("Kamu belum login sebagai role apapun. Silahkan login terlebih dahulu.\n\n"
               "     1. LOGIN: Masuk ke dalam akun yang sudah terdaftar\n"
               "     2. REGISTER: Membuat akun baru\n"
               "     3. SAVE : Menyimpan seluruh data\n"
               "     4. EXIT : Keluar dari rumah sakit\n"
                     );
    } else {
        // Kasus 2: Sudah login sebagai Dokter
        if (strcmp((*currentUser)->role, "dokter") == 0) {
            printf("Halo Dokter %s. Kamu memanggil command HELP. Kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n",
                   (*currentUser)->username);
            printf("     1. LOGOUT: Keluar dari akun yang sedang digunakan\n"
                   "     2. DIAGNOSIS: Melakukan diagnosis penyakit pasien berdasarkan kondisi tubuh pasien\n"
                   "     3. LUPA_PASSWORD: Melakukan update password apabila lupa\n"
                   "     4. LIHAT_DENAH: Menampilkan denah rumah sakit\n"
                   "     5. LIHAT_RUANGAN : Menampilkan isi ruangan dan antreannya\n"
                   "     6. DIAGNOSIS: Melakukan pengecekan penyakit terhadap pasien\n"
                   "     7. NGOBATIN : Memberikan obat kepada pasien secara terurut\n"
                   "     8. SAVE : Menyimpan seluruh data\n"
                   "     9. EXIT : Keluar dari rumah sakit\n"
                     );
        } 
        // Kasus 3: Sudah login sebagai Pasien
        else if (strcmp((*currentUser)->role, "pasien") == 0) {
            printf("Selamat datang, %s. Kamu memanggil command HELP. Kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n",
                   (*currentUser)->username);
            printf("     1. LOGOUT: Keluar dari akun yang sedang digunakan\n"
                   "     2. DAFTAR_CHECKUP: Mendaftarkan diri untuk pemeriksaan dokter\n"
                   "     3. LUPA_PASSWORD: Melakukan update password apabila lupa\n"
                   "     4. LIHAT_DENAH: Menampilkan denah rumah sakit\n"
                   "     5. LIHAT_RUANGAN : Menampilkan isi ruangan dan antreannya\n"
                   "     6. PULANGDOK: Pulang dari rumah sakit jika sudah meminum obat dengan benar\n"
                   "     7. DAFTAR_CHECKUP: Melakukan checkup, \n"
                   "     8. ANTRIAN: Melihat status antrian\n"
                   "     9. MINUM_OBAT : Meminum obat\n"
                   "     10. PENAWAR : Meminum penawar (mengeluarkan obat yang terakhir diminum)\n"
                   "     11. SAVE : Menyimpan seluruh data\n"
                   "     12. EXIT : Keluar dari rumah sakit\n"
                     );
        } 
        // Kasus 4: Sudah login sebagai Manager
        else if (strcmp((*currentUser)->role, "manager") == 0) {
            printf("Halo Manager %s. Kenapa kamu memanggil command HELP? Kan kamu manager, tapi yasudahlah kamu pasti sedang kebingungan.\nKata-kata hari ini: Lu Punya Duit, Lu Punya Kuasa!\nBerikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n",
                   (*currentUser)->username);
            printf("     1. LOGOUT: Keluar dari akun yang sedang digunakan\n"
                   "     2. TAMBAH_DOKTER: Mendaftarkan dokter baru ke sistem\n"
                   "     3. LUPA_PASSWORD: Melakukan update password apabila user lupa\n"
                   "     4. LIHAT_DENAH: Menampilkan denah rumah sakit\n"
                   "     5. LIHAT_RUANGAN : Menampilkan isi ruangan dan antreannya\n"
                   "     6. LIHAT_USER: Menampilkan data seluruh penggun\n"
                   "     7. LIHAT_PASIEN : Menampilkan data seluruh pasien\n"
                   "     8. LIHAT_DOKTER: Menampilkan data seluruh dokter\n"
                   "     9. CARI_USER : Mencari data pengguna secara spesifik\n"
                   "     10. LIHAT_SEMUA_ANTRIAN : Menampilkan denah diikuti detail ruangan yang tidak kosong\n"
                   "     11. TAMBAH_DOKTER: Menambahkan dokter baru\n"
                   "     12. ASSIGN_DOKTER : Memindahkan dokter ke ruangan tertentu\n"
                   "     13. SAVE : Menyimpan seluruh data\n"
                   "     14. EXIT : Keluar dari rumah sakit\n"
                     );
        }
    }

    // Footnote yang sama untuk semua kondisi
    printf("\nFootnote:\n"
           "     1. Untuk menggunakan aplikasi, silahkan masukkan nama fungsi yang terdaftar\n"
           "     2. Jangan lupa untuk memasukkan input yang valid\n");
}
