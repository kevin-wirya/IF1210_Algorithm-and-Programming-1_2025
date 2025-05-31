#include "common.h"

void daftarDataCheckup(ListDin *User, int id) {
    printf("Silakan masukkan data check-up Anda:\n");
    float suhu_tubuh;
    int tekanan_darah_sistolik, tekanan_darah_diastolik;
    int detak_jantung;
    float saturasi_oksigen;
    int kadar_gula_darah;
    float berat_badan;
    int tinggi_badan;
    int kadar_kolesterol;
    int trombosit;

    // Suhu Tubuh
    while (1) {
        printf("Suhu Tubuh (Celcius): ");
        if (scanf(" %f", &suhu_tubuh) != 1 || suhu_tubuh < 0.0 || suhu_tubuh > 60.0) {
            printf("Suhu tubuh harus berupa angka positif dan di antara 0.0 hingga 60.0.\n");
            while(getchar() != '\n'); 
        } else {
            break;
        }
    }

    // Tekanan Darah
    while (1) {
        printf("Tekanan Darah (sistol/diastol, contoh 120 80): ");
        if (scanf(" %d %d", &tekanan_darah_sistolik, &tekanan_darah_diastolik) != 2
            || tekanan_darah_sistolik < 1 || tekanan_darah_diastolik < 1
            || tekanan_darah_sistolik > 200 || tekanan_darah_diastolik > 200) {
            printf("Tekanan darah harus berupa angka positif dan di antara 1 hingga 200.\n");
            while(getchar() != '\n'); 
        } else {
            break;
        }
    }

    // Detak Jantung
    while (1) {
        printf("Detak Jantung (bpm): ");
        if (scanf(" %d", &detak_jantung) != 1 || detak_jantung < 1 || detak_jantung > 220) {
            printf("Detak jantung harus berupa angka positif dan di antara 1 hingga 220 bpm.\n");
            while(getchar() != '\n');
        } else {
            break;
        }
    }

    // Saturasi Oksigen
    while (1) {
        printf("Saturasi Oksigen (%%): ");
        if (scanf(" %f", &saturasi_oksigen) != 1 || saturasi_oksigen < 1.0 || saturasi_oksigen > 100.0) {
            printf("Saturasi oksigen harus berupa angka positif dan di antara 1.0 hingga 100.0.\n");
            while(getchar() != '\n');
        } else {
            break;
        }
    }

    // Kadar Gula Darah
    while (1) {
        printf("Kadar Gula Darah (mg/dL): ");
        if (scanf(" %d", &kadar_gula_darah) != 1 || kadar_gula_darah < 1 || kadar_gula_darah > 1000) {
            printf("Kadar gula darah harus berupa angka positif dan di antara 1 hingga 1000 mg/dL.\n");
            while(getchar() != '\n');
        } else {
            break;
        }
    }

    // Berat Badan
    while (1) {
        printf("Berat Badan (kg): ");
        if (scanf(" %f", &berat_badan) != 1 || berat_badan < 1 || berat_badan > 500) {
            printf("Berat badan harus berupa angka positif dan di antara 1 hingga 500 kg.\n");
            while(getchar() != '\n');
        } else {
            break;
        }
    }

    // Tinggi Badan
    while (1) {
        printf("Tinggi Badan (cm): ");
        if (scanf(" %d", &tinggi_badan) != 1 || tinggi_badan < 1 || tinggi_badan > 400) {
            printf("Tinggi badan harus berupa angka positif dan di antara 1 hingga 400 cm.\n");
            while(getchar() != '\n');
        } else {
            break;
        }
    }

    // Kadar Kolesterol
    while (1) {
        printf("Kadar Kolestrol (mg/dL): ");
        if (scanf(" %d", &kadar_kolesterol) != 1 || kadar_kolesterol < 0 || kadar_kolesterol > 1000) {
            printf("Kadar kolesterol harus berupa angka positif dan di antara 0 hingga 1000 mg/dL.\n");
            while(getchar() != '\n');
        } else {
            break;
        }
    }

    // Trombosit
    while (1) {
        printf("Trombosit (ribu/µL): ");
        if (scanf(" %d", &trombosit) != 1 || trombosit < 0 || trombosit > 1000000) {
            printf("Trombosit harus berupa angka positif dan di antara 0 hingga 1000000 ribu/µL.\n");
            while(getchar() != '\n');
        } else {
            break;
        }
    }

    // Simpan ke User
    int idx = findIndexById(*User, id);
    if (idx == -1) {
        printf("User ID %d tidak ditemukan di buffer!\n", id);
        return;
    }

    printf("%d", idx);
    User->buffer[idx].suhu_tubuh = suhu_tubuh;
    User->buffer[idx].tekanan_darah_sistolik = tekanan_darah_sistolik;
    User->buffer[idx].tekanan_darah_diastolik = tekanan_darah_diastolik;
    User->buffer[idx].detak_jantung = detak_jantung;
    User->buffer[idx].saturasi_oksigen = saturasi_oksigen;
    User->buffer[idx].kadar_gula_darah = kadar_gula_darah;
    User->buffer[idx].berat_badan = berat_badan;
    User->buffer[idx].tinggi_badan = tinggi_badan;
    User->buffer[idx].kadar_kolesterol = kadar_kolesterol;
    User->buffer[idx].trombosit = trombosit;

    printf("\nData check-up berhasil dimasukkan!\n");
}

void checkup(Denah *peta, ListDin *users, User *current_user) {
    if (current_user == NULL) {
        printf("Kamu harus login terlebih dahulu.\n");
        return;
    }

    if(strcmp(current_user->role, "pasien") != 0) {
        printf("Hey, kamu bukan pasien!\n");
        return;
    }
    
    int queue_capacity = 3;
    int roww = -1, coll = -1;

    // Cek apakah user sudah mendaftar sebelumnya
    if (cariUserDiAntrianRuangan(*peta, current_user->id, &roww, &coll) != -1 ||
        cariUserDiDalamRuangan(*peta, current_user->id, &roww, &coll) != -1) {
        printf("Anda sudah terdaftar dalam antrian check-up!\n");
        printf("Silakan selesaikan check-up yang sudah terdaftar terlebih dahulu.\n");
        return;
    }

    // Isi data checkup user
    daftarDataCheckup(users, current_user->id);

    int count = 0;
    int arr_id_dokter[100];
    char ruangan[10];
    char nama_dokter[100];

    printf("\nBerikut adalah daftar dokter yang tersedia:\n");
    for (int i = 0; i < peta->rows; i++) {
        for (int j = 0; j < peta->cols; j++) {
            if (peta->status_ruangan[i][j] != 0 &&
                lengthQueue(&peta->antrian_ruangan[i][j]) < queue_capacity) {

                char *dokter_nama = findNameById(users, peta->status_ruangan[i][j]);
                strcpy(nama_dokter, (dokter_nama == NULL || strlen(dokter_nama) == 0) ? "Unknown" : dokter_nama);

                toCharacter(i, j, ruangan);
                arr_id_dokter[count] = peta->status_ruangan[i][j];

                printf("%d. Dr. %s - Spesialisasi Umum - Ruangan %s (Antrian: %d orang)\n",
                       count + 1, nama_dokter, ruangan, lengthQueue(&peta->antrian_ruangan[i][j]));
                count++;
            }
        }
    }

    if (count == 0) {
        printf("Ups, tidak ada dokter yang tersedia!\n");
        return;
    }

    int n;
    while (1) {
        printf("\nPilih dokter (1-%d): ", count);
        if (scanf(" %d", &n) != 1 || n < 1 || n > count) {
            printf("Pilihan tidak valid. Silakan coba lagi.\n");
            while (getchar() != '\n');
        } else {
            break;
        }
    }

    idDoktertoRuangan(arr_id_dokter[n - 1], *peta, &roww, &coll);
    toCharacter(roww, coll, ruangan);

    int banyakpasien = banyakPasienDiRuangan(*peta, roww, coll);

    if (banyakpasien < peta->kapasitas_ruangan) {
        enqueue(&peta->dalam_ruangan[roww][coll], current_user->id);
        printf("\nPendaftaran check-up berhasil!\n");
        printf("Anda berada dalam ruangan %s, dokter Anda adalah Dr. %s.\n",
               ruangan, findNameById(users, arr_id_dokter[n - 1]));
        printf("Posisi Anda dalam ruangan: %d.\n", banyakPasienDiRuangan(*peta, roww, coll));
    } else if (lengthQueue(&peta->antrian_ruangan[roww][coll]) < queue_capacity) {
        enqueue(&peta->antrian_ruangan[roww][coll], current_user->id);
        printf("\nPendaftaran check-up berhasil!\n");
        printf("Anda terdaftar pada antrian Dr. %s di ruangan %s.\n",
               findNameById(users, arr_id_dokter[n - 1]), ruangan);
        printf("Posisi antrian Anda: %d\n", lengthQueue(&peta->antrian_ruangan[roww][coll]));
    } else {
        printf("Maaf, antrian untuk dokter ini sudah penuh.\n");
    }

    printf("\n");
}
