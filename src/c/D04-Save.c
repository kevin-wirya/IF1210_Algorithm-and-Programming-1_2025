#include "common.h"

void saveData(ListDin* users, ListStatObat* list_obat, ListStatPenyakit* list_penyakit, ListStatObatPenyakit* list_obat_penyakit, Denah* denah_rumah_sakit) {
    char folder_name[100];
    printf("Masukkan nama folder: ");
    scanf("%s", folder_name);

    char path[200];
    sprintf(path, "file/%s", folder_name);

    printf("\nSaving all data...\n\n");

    struct stat st_data = {0};
    if (stat("file", &st_data) == -1) {
        mkdir("file", 0700);
        printf("Membuat folder data...\n");
    }

    struct stat st = {0};
    if (stat(path, &st) == -1) {
        mkdir(path, 0700);
        printf("Membuat folder %s...\n", path);
    }

    // =========================================== SAVE USERS =======================================
    char userFilePath[300];
    sprintf(userFilePath, "%s/user.csv", path);
    FILE* userFile = fopen(userFilePath, "w");
    if (userFile == NULL) {
        perror("fopen");
        printf("Gagal menyimpan file user.csv.\n");
        return;
    }

    fprintf(userFile, "id;username;password;role;riwayat_penyakit;suhu_tubuh;tekanan_darah_sistolik;tekanan_darah_diastolik;"
                      "detak_jantung;saturasi_oksigen;kadar_gula_darah;berat_badan;tinggi_badan;kadar_kolesterol;"
                      "trombosit\n");

    for (int i = 0; i < users->nEff; i++) {
        User u = users->buffer[i];
        if (u.id == 0) {
            continue; 
        }

        if(strcmp(u.role, "pasien") == 0) {
            fprintf(userFile, "%d;%s;%s;%s;%s;%.1f;%d;%d;%d;%.1f;%d;%.1f;%d;%d;%d\n",
            u.id, u.username, u.password, u.role, u.riwayat_penyakit, u.suhu_tubuh, u.tekanan_darah_sistolik,
            u.tekanan_darah_diastolik, u.detak_jantung, u.saturasi_oksigen, u.kadar_gula_darah,
            u.berat_badan, u.tinggi_badan, u.kadar_kolesterol, u.trombosit);
        } else {
            fprintf(userFile, "%d;%s;%s;%s;;;;;;;;;;;\n",
            u.id, u.username, u.password, u.role);
        }
    }

    fclose(userFile);

    // ==================================================== SAVE OBAT ============================================
    char obatFilePath[300];
    sprintf(obatFilePath, "%s/obat.csv", path);
    FILE* obatFile = fopen(obatFilePath, "w");
    if (obatFile == NULL) {
        perror("fopen");
        printf("Gagal menyimpan file obat.csv.\n");
        return;
    }

    fprintf(obatFile, "obat_id;nama_obat\n");
    for (int i = 0; i < list_obat->nEff; i++) {
        Obat o = list_obat->buffer[i];
        fprintf(obatFile, "%d;%s\n", o.obat_id, o.nama_obat);
    }
    fclose(obatFile);

    //===================================================== SAVE PENYAKIT =================================================
    char penyakitFilePath[300];
    sprintf(penyakitFilePath, "%s/penyakit.csv", path);
    FILE* penyakitFile = fopen(penyakitFilePath, "w");
    if (penyakitFile == NULL) {
        perror("fopen");
        printf("Gagal menyimpan file penyakit.csv.\n");
        return;
    }

    fprintf(penyakitFile,
        "id;nama_penyakit;suhu_tubuh_min;suhu_tubuh_max;tekanan_darah_sistolik_min;tekanan_darah_sistolik_max;"
        "tekanan_darah_diastolik_min;tekanan_darah_diastolik_max;detak_jantung_min;detak_jantung_max;saturasi_oksigen_min;"
        "saturasi_oksigen_max;kadar_gula_darah_min;kadar_gula_darah_max;berat_badan_min;berat_badan_max;tinggi_badan_min;"
        "tinggi_badan_max;kadar_kolesterol_min;kadar_kolesterol_max;trombosit_min;trombosit_max\n");

    for (int i = 0; i < list_penyakit->nEff; i++) {
        Penyakit p = list_penyakit->buffer[i];
        if (p.id == 0) {
            continue;
        }

        fprintf(penyakitFile, "%d;%s;%.2f;%.2f;%d;%d;%d;%d;%d;%d;%.2f;%.2f;%d;%d;%.2f;%.2f;%d;%d;%d;%d;%d;%d\n",
            p.id, p.nama_penyakit, p.suhu_tubuh_min, p.suhu_tubuh_max,
            p.tekanan_darah_sistolik_min, p.tekanan_darah_sistolik_max,
            p.tekanan_darah_diastolik_min, p.tekanan_darah_diastolik_max,
            p.detak_jantung_min, p.detak_jantung_max,
            p.saturasi_oksigen_min, p.saturasi_oksigen_max,
            p.kadar_gula_darah_min, p.kadar_gula_darah_max,
            p.berat_badan_min, p.berat_badan_max,
            p.tinggi_badan_min, p.tinggi_badan_max,
            p.kadar_kolesterol_min, p.kadar_kolesterol_max,
            p.trombosit_min, p.trombosit_max);
    }
    fclose(penyakitFile);

    // ===================================== SAVE OBAT PENYAKIT ======================================================
    char obatPenyakitFilePath[300];
    sprintf(obatPenyakitFilePath, "%s/obat_penyakit.csv", path);
    FILE* obatPenyakitFile = fopen(obatPenyakitFilePath, "w");
    if (obatPenyakitFile == NULL) {
        perror("fopen");
        printf("Gagal menyimpan file obat_penyakit.csv.\n");
        return;
    }

    // Tulis header relasi
    fprintf(obatPenyakitFile, "obat_id;penyakit_id;urutan_minum\n");

    // Tulis data
    for (int i = 0; i < list_obat_penyakit->nEff; i++) {
        ObatPenyakit op = list_obat_penyakit->buffer[i];
        fprintf(obatPenyakitFile, "%d;%d;%d\n", op.obat_id, op.penyakit_id, op.urutan_minum);
    }

    fclose(obatPenyakitFile);

    // ================================================ SAVE CONFIG ======================================================
    char configFilePath[300];
    sprintf(configFilePath, "%s/config.txt", path);
    FILE* configFile = fopen(configFilePath, "w");
    if (configFile == NULL) {
        perror("fopen");
        printf("Gagal membuat file config.txt\n");
        return;
    }

    // rows, cols denah_rumah_sakit
    fprintf(configFile, "%d %d\n", denah_rumah_sakit->rows, denah_rumah_sakit->cols);

    // kapasitas_ruangan, antrian
    fprintf(configFile, "%d %d\n", denah_rumah_sakit->kapasitas_ruangan, denah_rumah_sakit->kapasitas_antrian);

    // Status ruangan, pasien dalam ruangan dan antrian
    for (int i = 0; i < denah_rumah_sakit->rows; i++) {
        for (int j = 0; j < denah_rumah_sakit->cols; j++) {
            fprintf(configFile, "%d", denah_rumah_sakit->status_ruangan[i][j]);

            if(denah_rumah_sakit->status_ruangan[i][j] != 0 && banyakPasienDiRuangan(*denah_rumah_sakit, i, j) == 0) {
                fprintf(configFile, " 0");
            } 

            // Pasien dalam ruangan
            Node* currentNode = denah_rumah_sakit->dalam_ruangan[i][j].head;
            while (currentNode != NULL) {
                fprintf(configFile, " %d", currentNode->value);
                currentNode = currentNode->next;
            }

            // Pasien antrian ruangan
            currentNode = denah_rumah_sakit->antrian_ruangan[i][j].head;
            while (currentNode != NULL) {
                fprintf(configFile, " %d", currentNode->value);
                currentNode = currentNode->next;
            }
            fprintf(configFile, "\n");
        }
    }

    // Banyak pasien yang punya obat di inventory
    int pasien_dengan_obat = 0;
    for (int i = 0; i < users->nEff; i++) {
        if (users->buffer[i].inventory.arr != NULL) {
            int lenInv = inventoryLength(&users->buffer[i].inventory);
            if (lenInv > 0) {
                pasien_dengan_obat++;
            }
        }
    }
    fprintf(configFile, "%d\n", pasien_dengan_obat);

    // Pasien dengan inventory terisi
    for (int i = 0; i < users->nEff; i++) {
        if (users->buffer[i].inventory.arr == NULL) continue;
        int len = inventoryLength(&users->buffer[i].inventory);
        if (len > 0) {
            fprintf(configFile, "%d", users->buffer[i].id);
            for (int j = 0; j < len; j++) {
                int obat_id = getInventoryPasien(&users->buffer[i].inventory, j);
                fprintf(configFile, " %d", obat_id);
            }
            fprintf(configFile, "\n");
        }
    }

    // Banyak pasien yang telah minum obat
    int pasien_dengan_perut_terisi = 0;
    for (int i = 0; i < users->nEff; i++) {
        if (users->buffer[i].perut.top >= 0) {
            pasien_dengan_perut_terisi++;
        }
    }
    fprintf(configFile, "%d\n", pasien_dengan_perut_terisi);

    // Pasien yang sudah minum obat
    for (int i = 0; i < users->nEff; i++) {
        bersihkanPerut(&users->buffer[i].perut);

        if (users->buffer[i].perut.top < 0) continue;

        fprintf(configFile, "%d", users->buffer[i].id);
        // Print isi perut User dari bawah ke atas
        for (int j = 0; j <= users->buffer[i].perut.top; j++) {
            fprintf(configFile, " %d", users->buffer[i].perut.arr[j]);
        }
        fprintf(configFile, "\n");
    }

    fclose(configFile);

    // End process
    printf("Berhasil menyimpan data di folder %s!\n", path);
}


