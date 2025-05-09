#include "common.h"
#ifndef LUPAPASSWORD_H
#define LUPAPASSWORD_H

void RunLengthEncoding(char username[], char **hasil);
    // char *hasil;
    // char temp = username[0]; /*karakter yang terakhir muncul, diinisialisasi sebagai karakter pertama username*/
    // int count = 1; /*kemunculan karakter temp, diinisialisasi sebagai 1*/
    // int lastidx = -1; /*Menyimpan indeks terakhir yang terisi pada string hasil*/
    // for (int i = 1; i<sizeof(*username)/sizeof(char); i++){
    //     if (username[i] == temp){ /*Kalau karakter di indeks i masih sama dengan karakter indeks sebelumnya*/
    //         count++; /*count bertambah*/
    //     }
    //     if (username[i] != temp || i == (sizeof(*username)/sizeof(char))-1) {
    //         if (count>1){ /*kalau karakter temp telah muncul lebih dari satu kali*/
    //             hasil[lastidx+1] = count; /*pertama diisi dengan banyak kemunculan*/
    //             hasil[lastidx+2] = temp; /*diisi dengan karakter yang muncul */
    //             lastidx+=2;
    //         }
    //         else{
    //             hasil[lastidx+1] = temp; /*karena hanya muncul sekali, tidak perlu isi banyak kemunculan*/
    //             lastidx +=1; /*isi dengan karakter yang muncul*/
    //         }
    //         temp = username[i]; /*temp sekarang adalah karakter yang "dibaca" saat ini*/
    //         count = 1; /*reset count*/
    //     }

    // }
    // hasil[lastidx+1] = '\0';
    // return hasil;


int LupaPassword(User users[], int userCount);
    // char username[MAX_USERNAME_LENGTH];
    // char kodeUnik[MAX_USERNAME_LENGTH];
    // char passwordBaru[MAX_PASSWORD_LENGTH];

    // printf("Masukkan username: ");
    // scanf("%s", username);

    // printf("Masukkan kode unik: ");
    // scanf("%s", kodeUnik);
    // char hasilRLE[MAX_USERNAME_LENGTH];
    // strcpy(hasilRLE,RunLengthEncoding(username));

    // for (int i = 0; i < userCount; i++) {
    //     if (strcmp(users[i].username, username) == 0) { /*Jika username terdaftar*/
    //         if (strcmp(hasilRLE, kodeUnik) == 0) { /*Jika kode unik benar*/
    //             if (strcmp(users[i].role, "manager") == 0) {
    //                 printf("Halo Manager %s, silahkan daftar ulang password Anda!\n", users[i].username);
    //             } else if (strcmp(users[i].role, "dokter") == 0) {
    //                 printf("Halo Dokter %s, silahkan daftar ulang password Anda!\n", users[i].username);
    //             } else if (strcmp(users[i].role, "pasien") == 0) {
    //                 printf("Halo %s, silahkan daftar ulang password Anda!\n", users[i].username);
    //             }
    //             printf("Password baru: ");
    //             scanf(" %s", passwordBaru);
    //             strcpy(users[i].password, passwordBaru);
    //             login(users, userCount);

    //         } else { /*kode unik salah*/
    //             printf("Kode unik salah!\n");
    //             return 0;
    //         }
    //     } else{
    //         printf("Username tidak terdaftar\n");
    //     }
    // }

    // printf("Tidak ada Manager, Dokter, atau pun Pasien yang bernama %s!\n", username);
    // return 0;


#endif