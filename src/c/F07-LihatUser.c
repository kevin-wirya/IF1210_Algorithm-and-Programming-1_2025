#include "common.h"
#include <ctype.h>
#include <string.h>

// ========================
// Fungsi Pembanding untuk qsort()
// ========================

// Bandingkan ID secara ascending
int compareIDAsc(const void* a, const void* b) {
    return ((User*)a)->id - ((User*)b)->id;
}

// Bandingkan ID secara descending
int compareIDDesc(const void* a, const void* b) {
    return ((User*)b)->id - ((User*)a)->id;
}

// Bandingkan nama secara leksikografis ASC (case-insensitive)
int compareNamaAsc(const void* a, const void* b) {
    return strcasecmp(((User*)a)->username, ((User*)b)->username);
}

// Bandingkan nama secara leksikografis DESC (case-insensitive)
int compareNamaDesc(const void* a, const void* b) {
    return strcasecmp(((User*)b)->username, ((User*)a)->username);
}

// ========================
// Fungsi sorting array User
// ========================
// Param:
// - arr = array user
// - len = panjang array
// - by = 1 untuk ID, 2 untuk Nama
// - order = 1 untuk ASC, 2 untuk DESC
void sortUser(User* arr, int len, int by, int order) {
    if (by == 1) {
        qsort(arr, len, sizeof(User), order == 1 ? compareIDAsc : compareIDDesc);
    } else {
        qsort(arr, len, sizeof(User), order == 1 ? compareNamaAsc : compareNamaDesc);
    }
}

// ========================
// LIHAT_USER
// ========================
// Menampilkan seluruh user: ID, Nama, Role, Penyakit
void lihatUser(ListDin *users, User *current_user) {
    // Validasi hanya Manager yang bisa akses
    if (strcmp(current_user->role, "Manager") != 0) {
        printf("Fitur ini hanya bisa diakses oleh Manager!\n");
        return;
    }

    // Input metode pengurutan
    printf("Urutkan berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
    int by; scanf("%d", &by);
    printf("Urutan sort?\n1. ASC (A-Z)\n2. DESC (Z-A)\n>>> Pilihan: ");
    int order; scanf("%d", &order);

    // Buat salinan data user dan sort
    User* temp = malloc(sizeof(User) * users->nEff);
    memcpy(temp, users->buffer, sizeof(User) * users->nEff);
    sortUser(temp, users->nEff, by, order);

    // Cetak header
    printf("ID | Nama     | Role     | Penyakit\n");
    printf("-------------------------------------\n");

    // Cetak user
    for (int i = 0; i < users->nEff; i++) {
        printf("%d  | %-8s | %-8s | %s\n", 
               temp[i].id, 
               temp[i].username, 
               temp[i].role, 
               strcmp(temp[i].role, "Pasien") == 0 ? temp[i].riwayat_penyakit : "-");
    }

    free(temp);
}

// ========================
// LIHAT_PASIEN
// ========================
// Menampilkan user dengan role Pasien saja
void lihatPasien(ListDin *users, User *current_user) {
    if (strcmp(current_user->role, "Manager") != 0) {
        printf("Fitur ini hanya bisa diakses oleh Manager!\n");
        return;
    }

    // Input pengurutan
    printf("Urutkan berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
    int by; scanf("%d", &by);
    printf("Urutan sort?\n1. ASC (A-Z)\n2. DESC (Z-A)\n>>> Pilihan: ");
    int order; scanf("%d", &order);

    // Ambil semua user dengan role Pasien
    int count = 0;
    User* temp = malloc(sizeof(User) * users->nEff);
    for (int i = 0; i < users->nEff; i++) {
        if (strcmp(users->buffer[i].role, "Pasien") == 0) {
            temp[count++] = users->buffer[i];
        }
    }

    // Sort dan tampilkan
    sortUser(temp, count, by, order);
    printf("ID | Nama     | Penyakit\n");
    printf("-------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%d  | %-8s | %s\n", temp[i].id, temp[i].username, temp[i].riwayat_penyakit);
    }

    free(temp);
}

// ========================
// LIHAT_DOKTER
// ========================
// Menampilkan user dengan role Dokter saja
void lihatDokter(ListDin *users, User *current_user) {
    if (strcmp(current_user->role, "Manager") != 0) {
        printf("Fitur ini hanya bisa diakses oleh Manager!\n");
        return;
    }

    // Input pengurutan
    printf("Urutkan berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
    int by; scanf("%d", &by);
    printf("Urutan sort?\n1. ASC (A-Z)\n2. DESC (Z-A)\n>>> Pilihan: ");
    int order; scanf("%d", &order);

    // Ambil semua user dengan role Dokter
    int count = 0;
    User* temp = malloc(sizeof(User) * users->nEff);
    for (int i = 0; i < users->nEff; i++) {
        if (strcmp(users->buffer[i].role, "Dokter") == 0) {
            temp[count++] = users->buffer[i];
        }
    }

    // Sort dan tampilkan
    sortUser(temp, count, by, order);
    printf("ID | Nama\n");
    printf("-------------\n");
    for (int i = 0; i < count; i++) {
        printf("%d  | %s\n", temp[i].id, temp[i].username);
    }

    free(temp);
}
