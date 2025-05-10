#include "common.h"

void tambahDokter(ListDin* users, int *userCount, int* capacity, Set *usernameSet,User* currentuser){
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];

    if (strcmp(currentuser->role, "manager") != 0 )
    {
        printf("Penambahan dokter hanya bisa dilakukan oleh manager\n");
        return;
    }
    

    printf("Username: ");
    scanf("%s", username);
    
    // Pengecekan apakah Dokter sudah ada
    if (isInSet(usernameSet, username)) {
        printf("Registrasi gagal! dokter dengan nama %s sudah terdaftar.\n", username);
        return;
    }

    printf("Password: ");
    scanf("%s", password);

    // Cek dan expand kapasitas jika perlu
    if (*userCount >= *capacity) {
        *capacity *= 2; // Capacity diperbesar 2 kali lipat
        users->buffer = realloc(users->buffer, (*capacity) * sizeof(User));
    }

    // Tambahkan username ke dalam Set
    addToSet(usernameSet, username);

    // Tambahkan informasi dari user baru ke buffer
    User newUser;
    newUser.id = *userCount;
    strcpy(newUser.username, username);
    strcpy(newUser.password, password);
    strcpy(newUser.role, "dokter");




    users->buffer[*userCount] = newUser;
    (*userCount)++;
    users->nEff = *userCount;

}
