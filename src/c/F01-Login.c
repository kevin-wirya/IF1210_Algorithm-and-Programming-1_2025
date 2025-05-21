#include "common.h"

/* Login pengguna */
void login(ListDin* users, User** current_user) {
    if(*current_user != NULL){
        printf("Anda sedang login saat ini %s. Logout terlebih dahulu, donk!\n", (*current_user)->username);
        return;
    }

    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];

    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);

    for (int i = 0; i < users->nEff; i++) {
        User u = users->buffer[i];
        // Cek username, password, dan role dari user
        if (strcmp(u.username, username) == 0) {
            if (strcmp(u.password, password) == 0) {
                if (strcmp(u.role, "manager") == 0) {
                    printf("Selamat pagi Bos %s!\n", u.username); 
                } else if (strcmp(u.role, "dokter") == 0) {
                    printf("Selamat pagi Dokter %s!\n", u.username);
                } else if (strcmp(u.role, "pasien") == 0) { 
                    printf("Selamat pagi %s! Ada keluhan apa?\n", u.username); 
                }
                *current_user = &users->buffer[i];
                return;
            } else {
                printf("Username atau password salah untuk pengguna yang bernama %s!\n", username);
                return;
            }
        }
    }
    // Pesan yang ditampilkan saat user tidak dikenali
    printf("Tidak ada Manager, Dokter, atau pun Pasien yang bernama %s!\n", username);
    return;
}

