#include "common.h"

void runLengthEncoding(char username[], char **hasil){
    int len = strlen(username);
    *hasil = malloc(len*2 + 1);
    char temp = username[0]; /*karakter yang terakhir muncul, diinisialisasi sebagai karakter pertama username*/
    int count = 1; /*kemunculan karakter temp, diinisialisasi sebagai 1*/
    int lastidx = 0; /*Menyimpan indeks terakhir yang terisi pada string hasil*/
    for (int i = 1; i<len; i++){
        if (username[i] == temp){ /*Kalau karakter di indeks i masih sama dengan karakter indeks sebelumnya*/
            count++; /*count bertambah*/
        }
        else{
            if (count>1){ /*kalau karakter temp telah muncul lebih dari satu kali*/
                lastidx += sprintf(&(*hasil)[lastidx], "%d%c", count, temp);
            }
            else{
                (*hasil)[lastidx++] = temp; /*karena hanya muncul sekali, tidak perlu isi banyak kemunculan*/
            }
            temp = username[i]; /*temp sekarang adalah karakter yang "dibaca" saat ini*/
            count = 1; /*reset count*/
        }

    }
    if (count > 1) {
        lastidx += sprintf(&(*hasil)[lastidx], "%d%c", count, temp);
    } else {
        (*hasil)[lastidx++] = temp;
    }
    (*hasil)[lastidx] = '\0';
}

int lupaPassword(ListDin users, int userCount, User** current_user) {
    char username[MAX_USERNAME_LENGTH];
    char kodeUnik[MAX_USERNAME_LENGTH];
    char passwordBaru[MAX_PASSWORD_LENGTH];

    if(*current_user == NULL){
        printf("Hey! Jangan bobol sistem kami. Login terlebih dahulu, donk!\n");
        return 0;
    }

    printf("Masukkan username: ");
    scanf("%s", username);

    printf("Masukkan kode unik: ");
    scanf("%s", kodeUnik);

    
    int found = 0;
    for (int i = 0; i < userCount; i++) {
        if (strcmp((users.buffer[i]).username, username) == 0) { /*Jika username terdaftar*/
            found = 1;
            char *hasilRLE;
            runLengthEncoding(username, &hasilRLE);
            if (strcmp(hasilRLE, kodeUnik) == 0) { /*Jika kode unik benar*/
                if (strcmp((users.buffer[i]).role, "manager") == 0) {
                    printf("Halo Manager %s, silahkan daftar ulang password Anda!\n", (users.buffer[i]).username);
                } else if (strcmp((users.buffer[i]).role, "dokter") == 0) {
                    printf("Halo Dokter %s, silahkan daftar ulang password Anda!\n", (users.buffer[i]).username);
                } else if (strcmp((users.buffer[i]).role, "pasien") == 0) {
                    printf("Halo %s, silahkan daftar ulang password Anda!\n", (users.buffer[i]).username);
                }
                printf("Password baru: ");
                scanf(" %s", passwordBaru);
                strcpy((users.buffer[i]).password, passwordBaru);
                printf("\n****Password berhasil diganti****\n"); /*Ganti password belum dipastikan berhasil mengubah password*/
                free(hasilRLE);
                break;

            } else { /*kode unik salah*/
                printf("Kode unik salah!\n");
                free(hasilRLE);
                return 0;
            }
        } else{
            found = 0;
        }
    }
    if (!found){
        printf("Username tidak terdaftar\n");
        printf("Tidak ada Manager, Dokter, atau pun Pasien yang bernama %s!\n", username);
    }
    return 0;
}
