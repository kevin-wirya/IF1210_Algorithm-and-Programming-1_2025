#include "common.h"

void exitProgram(ListDin *users, ListStatObat *list_obat, ListStatPenyakit *list_penyakit, ListStatObatPenyakit *list_obat_penyakit, Denah *denah_rumah_sakit) {

    char pilihan[10];

    // Loop hingga input valid
    while (1) {
        printf("Apakah Anda mau melakukan penyimpanan file yang sudah diubah? (y/n) ");
        scanf("%s", pilihan);

        if (strcmp(pilihan, "y") == 0 || strcmp(pilihan, "Y") == 0) {
            saveData(users, list_obat, list_penyakit, list_obat_penyakit, denah_rumah_sakit);
            break;
        } else if (strcmp(pilihan, "n") == 0 || strcmp(pilihan, "N") == 0) {
            // Tidak melakukan save
            break;
        } else {
            // Input tidak valid
            printf("Input tidak valid. ");
        }
    }

    printf("Sampai jumpa di lain waktu. Nimons sayang kamu!\n");
    exit(0); // keluar program
}
