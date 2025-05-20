<<<<<<< HEAD
#include <common.h>

void exitProgram(ListDin *users, ListStatObat *list_obat, ListStatPenyakit *list_penyakit, ListStatObatPenyakit *list_obat_penyakit){

    char pilihan[10];

    // Loop hingga input valid
    while (1) {
        printf("Apakah Anda mau melakukan penyimpanan file yang sudah diubah? (y/n) ");
        scanf("%s", pilihan);

        if (strcmp(pilihan, "y") == 0 || strcmp(pilihan, "Y") == 0) {
            saveDataToCSV(users, list_obat, list_penyakit, list_obat_penyakit);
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
=======
#include <common.h>

void exitProgram(ListDin *users, ListStatObat *list_obat) {

    char pilihan[10];

    // Loop hingga input valid
    while (1) {
        printf("Apakah Anda mau melakukan penyimpanan file yang sudah diubah? (y/n) ");
        scanf("%s", pilihan);

        if (strcmp(pilihan, "y") == 0 || strcmp(pilihan, "Y") == 0) {
            char folder_name[100];
            printf("Masukkan nama folder: ");
            scanf("%s", folder_name);
            saveDataToCSV(users, list_obat, folder_name);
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
>>>>>>> main
}