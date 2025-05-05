#include "common.h"

int login(User users[], int userCount) {
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];

    printf("Masukkan username: ");
    scanf("%s", username);
    printf("Masukkan password: ");
    scanf("%s", password);

    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0) {
            if (strcmp(users[i].password, password) == 0) {
                if (strcmp(users[i].role, "manager") == 0) {
                    printf("Selamat pagi Manager %s!\n", users[i].username);
                } else if (strcmp(users[i].role, "dokter") == 0) {
                    printf("Selamat pagi Dokter %s!\n", users[i].username);
                } else if (strcmp(users[i].role, "pasien") == 0) {
                    printf("Selamat pagi %s! Ada keluhan apa ?\n", users[i].username);
                }
                return 1;
            } else {
                printf("Username atau password salah untuk pengguna yang bernama %s!\n", username);
                return 0;
            }
        }
    }

    printf("Tidak ada Manager, Dokter, atau pun Pasien yang bernama %s!\n", username);
    return 0;
}
