#include "common.h"

int compareIDAsc(const void* a, const void* b) {
    return ((User*)a)->id - ((User*)b)->id;
}

int compareIDDesc(const void* a, const void* b) {
    return ((User*)b)->id - ((User*)a)->id;
}
int compareNamaAsc(const void* a, const void* b) {
    return strcasecmp(((User*)a)->username, ((User*)b)->username);
}

int compareNamaDesc(const void* a, const void* b) {
    return strcasecmp(((User*)b)->username, ((User*)a)->username);
}

void sortUser(User* arr, int len, int by, int order) {
    if (by == 1) {
        qsort(arr, len, sizeof(User), order == 1 ? compareIDAsc : compareIDDesc);
    } else {
        qsort(arr, len, sizeof(User), order == 1 ? compareNamaAsc : compareNamaDesc);
    }
}

void lihatUser(ListDin *users, User *current_user) {
    // Validasi hanya Manager yang bisa akses
    if (!OnlyManager(current_user)) {
        return;  
    }

    // Input metode pengurutan
    printf("Urutkan berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
    int by; 
    scanf("%d", &by);
    printf("Urutan sort?\n1. ASC (A-Z)\n2. DESC (Z-A)\n>>> Pilihan: ");
    int order; 
    scanf("%d", &order);

    User* temp = malloc(sizeof(User) * users->nEff);
    memcpy(temp, users->buffer, sizeof(User) * users->nEff);
    sortUser(temp, users->nEff, by, order);
    printHeaderUser();
    for (int i = 0; i < users->nEff; i++) {
        if (temp[i].id == 0) continue;
        printf("%-4d  | %-20s | %-8s | %s\n", 
               temp[i].id, 
               temp[i].username, 
               temp[i].role, 
               strcmp(temp[i].role, "pasien") == 0 ? temp[i].riwayat_penyakit : "-");
    }

    free(temp);
}

void lihatPasien(ListDin *users, User *current_user) {
    if (!OnlyManager(current_user)) {
        return;  
    }
    printf("Urutkan berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
    int by; scanf("%d", &by);
    printf("Urutan sort?\n1. ASC (A-Z)\n2. DESC (Z-A)\n>>> Pilihan: ");
    int order; scanf("%d", &order);

    int count = 0;
    User* temp = malloc(sizeof(User) * users->nEff);
    for (int i = 0; i < users->nEff; i++) {
        if (strcmp(users->buffer[i].role, "pasien") == 0) {
            temp[count++] = users->buffer[i];
        }
    }

    sortUser(temp, count, by, order);
    printHeaderPasien();
    for (int i = 0; i < count; i++) {
        printf("%-4d  | %-20s | %s\n", temp[i].id, temp[i].username, temp[i].riwayat_penyakit);
    }

    free(temp);
}

void lihatDokter(ListDin *users, User *current_user) {
    if (!OnlyManager(current_user)) {
        return;  
    }
    printf("Urutkan berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
    int by; scanf("%d", &by);
    printf("Urutan sort?\n1. ASC (A-Z)\n2. DESC (Z-A)\n>>> Pilihan: ");
    int order; scanf("%d", &order);
    int count = 0;
    User* temp = malloc(sizeof(User) * users->nEff);
    for (int i = 0; i < users->nEff; i++) {
        if (strcmp(users->buffer[i].role, "dokter") == 0) {
            temp[count++] = users->buffer[i];
        }
    }
    sortUser(temp, count, by, order);
    printf("ID   | Nama              \n");
    printf("---------------------------n");
    for (int i = 0; i < count; i++) {
        printf("%-4d  | %-20s\n", temp[i].id, temp[i].username);
    }

    free(temp);
}
