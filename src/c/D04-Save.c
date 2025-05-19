#include "common.h"

#include "common.h"
#include <stdio.h>
#include <sys/stat.h>

#include "common.h"
#include <stdio.h>
#include <sys/stat.h>

void saveDataToCSV(ListDin* users, ListStatObat* list_obat, const char* folderName) {
    // Menggunakan folderName yang dimasukkan oleh pengguna
    char path[200];
    sprintf(path, "file/%s", folderName);

    printf("\nSaving all data...\n\n");

    // Memastikan folder data ada
    struct stat st_data = {0};
    if (stat("file", &st_data) == -1) {
        mkdir("file", 0700);  // Membuat folder "data" jika tidak ada
        printf("Membuat folder data...\n");
    }

    // Cek apakah folder tujuan ada
    struct stat st = {0};
    if (stat(path, &st) == -1) {
        mkdir(path, 0700);  // Membuat folder dengan nama folder yang diminta
        printf("Membuat folder %s...\n", path);
    }

    // Simpan user ke CSV
    char userFilePath[300];
    sprintf(userFilePath, "%s/user.csv", path);
    FILE* userFile = fopen(userFilePath, "w");  // Open file in write mode (overwrite)
    if (userFile == NULL) {
        perror("fopen");
        printf("Gagal menyimpan file user.csv.\n");
        return;
    }

    // Menulis header untuk user
    fprintf(userFile, "id;username;password;role;riwayat_penyakit;suhu_tubuh;tekanan_darah_sistolik;tekanan_darah_diastolik;"
                      "detak_jantung;saturasi_oksigen;kadar_gula_darah;berat_badan;tinggi_badan;kadar_kolesterol;kadar_kolesterol_ldl;"
                      "trombosit\n");

    // Menulis data user ke file CSV
    for (int i = 0; i < users->nEff; i++) {
        User user = users->buffer[i];
        fprintf(userFile, "%d;%s;%s;%s;%s;%.1f;%d;%d;%d;%.1f;%d;%.1f;%d;%d;%d;%d\n",
            user.id,
            user.username,
            user.password,
            user.role,
            user.riwayat_penyakit,
            user.suhu_tubuh,
            user.tekanan_darah_sistolik,
            user.tekanan_darah_diastolik,
            user.detak_jantung,
            user.saturasi_oksigen,
            user.kadar_gula_darah,
            user.berat_badan,
            user.tinggi_badan,
            user.kadar_kolesterol,
            user.kadar_kolesterol_ldl,
            user.trombosit);
    }

    fclose(userFile);  // Menutup file user.csv

    // Simpan obat ke CSV
    char obatFilePath[300];
    sprintf(obatFilePath, "%s/obat.csv", path);
    FILE* obatFile = fopen(obatFilePath, "w");  // Open file in write mode (overwrite)
    if (obatFile == NULL) {
        perror("fopen");
        printf("Gagal menyimpan file obat.csv.\n");
        return;
    }

    // Menulis header untuk obat
    fprintf(obatFile, "obat_id;nama_obat\n");

    // Menulis data obat ke file CSV
    for (int i = 0; i < list_obat->nEff; i++) {
        Obat obat = list_obat->buffer[i];
        fprintf(obatFile, "%d;%s\n", obat.obat_id, obat.nama_obat);
    }

    fclose(obatFile);  // Menutup file obat.csv
    printf("Berhasil menyimpan data di folder %s!\n", path);  // Pesan keberhasilan dengan folder yang sesuai
}

