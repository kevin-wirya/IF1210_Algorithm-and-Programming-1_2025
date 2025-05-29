// #include "common.h"

// //Validasi dulu bahwa yang sedang login adalah pasien

// boolean validasi(float input, float batas_bawah, float batas_atas){
//     if (input>=batas_bawah && input<=batas_atas){
//         return TRUE;
//     }
//     else{
//         return FALSE;
//     }
// }

// void daftarDataCheckup(ListDin *User, int id){
//     printf("Silahkan masukkan data checkup Anda!\n");
//     float suhu_tubuh;
//     int tekanan_darah_sistolik;
//     int tekanan_darah_diastolik;
//     int detak_jantung;
//     float saturasi_oksigen;
//     int kadar_gula_darah;
//     float berat_badan;
//     int tinggi_badan;
//     int kadar_kolesterol;
//     int kadar_kolesterol_ldl;
//     int trombosit;
//     printf("Suhu Tubuh (Celcius): ");
//     scanf(" %f", &suhu_tubuh);
//     while (!validasi(suhu_tubuh, 0.0, 60.0)){
//         printf("Suhu tubuh harus di antara rentang 0.0 hingga 60.0 Celcius.\n");
//         printf("Suhu Tubuh (Celcius): ");
//         scanf(" %f", &suhu_tubuh);
//     };
    
//     printf("Tekanan Darah (sistol/diastol, contoh 120 80): ");
//     scanf(" %d %d", &tekanan_darah_sistolik, &tekanan_darah_diastolik);
//     while (!validasi(tekanan_darah_sistolik, 0.0, 500.0) || !validasi(tekanan_darah_diastolik, 0.0, 500.0)){
//         printf("Tekanan darah harus di antara rentang 0 hingga 500.\n");
//         printf("Tekanan Darah (sistol/diastol, contoh 120 80): ");
//         scanf(" %d %d", &tekanan_darah_sistolik, &tekanan_darah_diastolik);
//     };

//     printf("Detak Jantung (bpm): ");
//     scanf(" %d", &detak_jantung);
//     while (!validasi(detak_jantung, 0.0, 300.0)){
//         printf("Detak jantung harus di antara 0 hingga 300 bpm.\n");
//         printf("Detak Jantung (bpm): ");
//         scanf(" %d", &detak_jantung);
//     };

//     printf("Saturasi Oksigen (%%): ");
//     scanf(" %f", &saturasi_oksigen);
//     while (!validasi(saturasi_oksigen, 0.0, 100.0)){
//         printf("Saturasi oksigen harus di antara 0.0 hingga 100.0.\n");
//         printf("Saturasi Oksigen (%%): ");
//         scanf(" %f", &saturasi_oksigen);
//     };

//     printf("Kadar Gula Darah (mg/dL): ");
//     scanf(" %d", &kadar_gula_darah);
//     while (!validasi(kadar_gula_darah, 0.0, 1000.0)){
//         printf("Kadar gula darah harus di antara 0.0 hingga 1000.0 mg/dL.\n");
//         printf("Kadar Gula Darah (mg/dL): ");
//         scanf(" %d", &kadar_gula_darah);
//     };

//     printf("Berat Badan (kg): ");
//     scanf(" %f", &berat_badan);
//     while (!validasi(berat_badan, 1, 1000)){
//         printf("Berat badan harus di antara 1 hingga 1000 kg.\n");
//         printf("Berat Badan (kg): ");
//         scanf(" %f", &berat_badan);
//     };

//     printf("Tinggi badan (cm): ");
//     scanf(" %d", &tinggi_badan);
//     while (!validasi(tinggi_badan, 1, 1000)){
//         printf("Tinggi badan harus di antara 1 hingga 1000 cm.\n");
//         printf("Tinggi badan (cm): ");
//         scanf(" %d", &tinggi_badan);
//     };

//     printf("Kadar kolesterol (mg/dL): ");
//     scanf(" %d", &kadar_kolesterol);
//     while (!validasi(kadar_kolesterol, 1, 1000)){
//         printf("Kadar kolesterol harus di antara 1 hingga 1000 mg/dL.\n");
//         printf("Kadar kolesterol (mg/dL): ");
//         scanf(" %d", &kadar_kolesterol);
//     };

//     printf("Kadar kolesterol LDL (mg/dL): ");
//     scanf(" %d", &kadar_kolesterol_ldl);
//     while (!validasi(kadar_kolesterol_ldl, 1, 999)){
//         printf("Kadar kolesterol harus di antara 1 hingga 999 mg/dL.\n");
//         printf("Kadar kolesterol LDL (mg/dL): ");
//         scanf(" %d", &kadar_kolesterol_ldl);
//     };

//     printf("Trombosit (ribu/µL): ");
//     scanf(" %d", &trombosit);
//     while (!validasi(trombosit, 1, 1000000)){
//         printf("Trombosit harus di antara 1 hingga 1000000 ribu/µL.\n");
//         printf("Trombosit (ribu/µL): ");
//         scanf(" %d", &trombosit);
//     };

//     User->buffer[id].suhu_tubuh = suhu_tubuh;
//     User->buffer[id].tekanan_darah_diastolik = tekanan_darah_diastolik;
//     User->buffer[id].suhu_tubuh = suhu_tubuh;
//     User->buffer[id].tekanan_darah_sistolik = tekanan_darah_sistolik;
//     User->buffer[id].detak_jantung = detak_jantung;
//     User->buffer[id].saturasi_oksigen = saturasi_oksigen;
//     User->buffer[id].kadar_gula_darah = kadar_gula_darah;
//     User->buffer[id].berat_badan = berat_badan;
//     User->buffer[id].tinggi_badan = tinggi_badan;
//     User->buffer[id].kadar_kolesterol = kadar_kolesterol;
//     User->buffer[id].kadar_kolesterol_ldl = kadar_kolesterol_ldl;
//     User->buffer[id].trombosit = trombosit;
// }

// boolean isRuanganPenuh(Denah peta, int row, int col){
//     return (banyakPasienDiRuangan(peta, row, col) == peta.kapasitas);
// }

// void checkup(Denah peta, ListDin *users, User *current_user){
//     int queue_capacity = 3; //Diganti menjadi kapasitas queue nanti, ini hanya variabel sementara
//     int roww = -1;
//     int coll = -1;
//     if (cariUserDiAntrianRuangan(peta, current_user->id, &roww, &coll) != -1 || cariUserDiDalamRuangan(peta, current_user->id, &roww, &coll) != -1){
//         printf("Anda sudah terdaftar dalam antrian check-up!\nSilakan selesaikan check-up yang sudah terdaftar terlebih dahulu.\n");
//         return;
//     }
//     int count = 0;
//     int arr_id_dokter[100];
//     daftarDataCheckup(users, current_user->id);
//     char nama_dokter[100];
//     char ruangan[10];
//     printf("======================================================================\n");
//     printf("Berikut adalah daftar dokter yang tersedia: \n");
//     for (int i = 0; i<peta.rows; ++i){ //Menunjukkan daftar dokter yang tersedia, termasuk yang dalam ruangannya udah penuh
//         for (int j = 0; j<peta.cols; ++j){
//             strcpy(ruangan, "");
//             if (peta.status_ruangan[i][j] != 0 && (lengthQueue(&peta.antrian_ruangan[i][j]) < queue_capacity)){
//                 strcpy(nama_dokter, findNameById(users, peta.status_ruangan[i][j]));
//                 toCharacter(i, j, ruangan);
//                 arr_id_dokter[count] = peta.status_ruangan[i][j];
//                 printf("%d. %s - Spesialisasi Umum - Ruangan %s (Dalam Ruangan: %d; Antrian: %d)\n", count+1, nama_dokter, ruangan, lengthQueue(&peta.dalam_ruangan[i][j]), lengthQueue(&peta.antrian_ruangan[i][j]));
//                 count++;
//             }
//         }
//     }
//     if (count>0){
//         printf("Pilih dokter (1-%d): ", (count));
//         int n;
//         scanf(" %d", &n);
//         strcpy(ruangan, "");
//         idDoktertoRuangan(arr_id_dokter[n-1], peta, &roww, &coll);
//         toCharacter(roww, coll, ruangan);
//         int banyakpasien = banyakPasienDiRuangan(peta, roww, coll);
//         if (banyakpasien<peta.kapasitas){ //Kalau masih ada tempat kosong di dalam ruangan, langsung masuk ke dalam ruangan
//             enqueue(&peta.dalam_ruangan[roww][coll], current_user->id);
//             printf("Pendaftaran checkup berhasil!\n");
//             printf("Anda berada dalam ruangan %s, dokter Anda adalah dr. %s.\n", ruangan, findNameById(users, arr_id_dokter[n-1]));
//             printf("Posisi Anda dalam ruangan: %d.\n", banyakPasienDiRuangan(peta, roww, coll));
//         }
//         else if (lengthQueue(&peta.antrian_ruangan[roww][coll]) < queue_capacity){ //Kalau dalam ruangan sudah penuh, masuk ke antrian
//             enqueue(&peta.antrian_ruangan[roww][coll], current_user->id);
//             printf("Pendaftaran checkup berhasil!\n");
//             printf("Anda terdaftar pada antrian dr. %s di ruangan %s.\n", findNameById(users, arr_id_dokter[n-1]), ruangan);
//             printf("Posisi antrian Anda: (%d+)%d.\n", banyakPasienDiRuangan(peta, roww, coll), lengthQueue(&peta.antrian_ruangan[roww][coll]));
//         }
//     }
//     else{
//         printf("Ups, tidak ada dokter yang tersedia!\n");
//     }
// }