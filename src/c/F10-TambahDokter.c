#include "common.h"

/* Max ID dari ListDin yang sudah ada sebelumnya */
static int maxid(ListDin *users){
    int lastmax = -1;
    for(int i = 0; i < users->nEff; i++){
        if(lastmax < users->buffer[i].id){
            lastmax = users->buffer[i].id;
        }
    }
    return lastmax;
}

void tambahDokter(ListDin* users, int *userCount, int* capacity, Set *usernameSet,User* currentuser){
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    if (currentuser == NULL)
    {
        printf("Login terlebih dahulu!\n");
        return;
    }

    if (strcmp(currentuser->role, "manager") != 0 )
    {
        printf("Penambahan dokter hanya bisa dilakukan oleh manager!\n");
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
    newUser.id = maxid(users) + 1;
    strcpy(newUser.username, username);
    strcpy(newUser.password, password);
    strcpy(newUser.role, "dokter");

    strcpy(newUser.riwayat_penyakit, "-");
    newUser.suhu_tubuh = 0.0;
    newUser.tekanan_darah_sistolik = 0;
    newUser.tekanan_darah_diastolik = 0;
    newUser.detak_jantung = 0;
    newUser.saturasi_oksigen = 0.0;
    newUser.kadar_gula_darah = 0;
    newUser.berat_badan = 0.0;
    newUser.tinggi_badan = 0;
    newUser.kadar_kolesterol = 0;
    newUser.trombosit = 0;

    users->buffer[*userCount] = newUser;
    (*userCount)++;
    users->nEff = *userCount;
}

/* Melakukan assign dokter ke ruangan baru */
void assignDokter(Denah* peta, ListDin* users, User* currentuser) {
    char username[50];
    char ruangan[50];
    char ruangan2[50];
    int row = 0, col = 0;
    int idxDokter;
    int idDokter;
    int assigned = 0;
    int oldRow = -1, oldCol = -1;

    if (currentuser == NULL) {
        printf("Login terlebih dahulu!\n");
        return;
    }

    if (strcmp(currentuser->role, "manager") != 0) {
        printf("Assign dokter hanya bisa dilakukan oleh manager!\n");
        return;
    }

    printf("Username: ");
    scanf("%s", username);

    idxDokter = findIndexByName(users, username);

    if (idxDokter == -1) {
        printf("Tidak ada dokter atas nama %s.\n", username);
        return;
    }

    if (strcmp(users->buffer[idxDokter].role, "dokter") != 0) {
        printf("%s bukanlah seorang dokter.\n", username);
        return;
    }

    idDokter = users->buffer[idxDokter].id;

    for (int i = 0; i < peta->rows; i++) {
        for (int j = 0; j < peta->cols; j++) {
            if (peta->status_ruangan[i][j] == idDokter) {
                assigned = 1;
                oldRow = i;
                oldCol = j;
                toCharacter(i, j, ruangan2);
                break;
            }
        }
        if (assigned) break;
    }

    if (assigned) {
        int totalPasien = lengthQueue(&peta->dalam_ruangan[oldRow][oldCol]) + lengthQueue(&peta->antrian_ruangan[oldRow][oldCol]);
        if (totalPasien > 0) {
            printf("Dokter %s sudah diassign ke ruangan %s dan masih memiliki pasien.\n", username, ruangan2);
            printf("Tidak dapat memindahkan dokter sebelum semua pasien keluar dari ruangan.\n");
            return;
        } else {
            peta->status_ruangan[oldRow][oldCol] = 0;
        }
    }

    printf("Ruangan: ");
    scanf("%s", ruangan);
    ToInteger(&row, &col, ruangan);
    while (row > peta->rows || col > peta->cols || row < 1 || col < 1) {
        printf("Ruangan berada di luar ukuran denah!\n");
        printf("Masukkan lagi kode ruangan: ");
        scanf("%s", ruangan);
        ToInteger(&row, &col, ruangan);
    }

    if (peta->status_ruangan[row - 1][col - 1] != 0) {
        int id = peta->status_ruangan[row - 1][col - 1];
        int idx = findIndexById(*users, id);
        if (idx != -1) {
            printf("Ruangan %s sudah ditempati oleh dokter %s.\n", ruangan, users->buffer[idx].username);
        } else {
            printf("Ruangan %s sudah ditempati oleh dokter ID %d.\n", ruangan, id);
        }
        printf("Silakan cari ruangan lain untuk dokter %s.\n", username);
        return;
    }

    // Assign dokter ke ruangan baru
    peta->status_ruangan[row - 1][col - 1] = idDokter;
    printf("Dokter %s berhasil diassign ke ruangan %s.\n", username, ruangan);
}







