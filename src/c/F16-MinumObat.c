#include "common.h"

void minumObat(User* current_user, ListStatObat list_obat) {
    if (current_user == NULL) {
        printf("Kamu harus login terlebih dahulu.\n");
        return;
    }

    if(strcmp(current_user->role, "pasien") != 0) {
        printf("Hey, kamu bukan pasien!\n");
        return;
    }

    if (current_user->inventory.arr == NULL || current_user->inventory.actualCapacity == 0) {
        printf("Kamu tidak memiliki obat.\n");
        return;
    }

    Queue* inv = &current_user->inventory.arr[0];

    if (inv->head == NULL) {
        printf("Kamu tidak memiliki obat.\n");
        return;
    }

    printInventory(current_user, list_obat);

    printf("Masukkan ID obat yang ingin diminum: ");
    int id;
    scanf("%d", &id);

    int idx_obat = searchObatByID(list_obat, id);
    if (idx_obat == -1) {
        printf("Obat dengan ID %d tidak ditemukan di daftar obat.\n", id);
        return;
    }

    if (!deleteInventoryByID(inv, id)) {
        printf("Obat dengan ID %d tidak ditemukan di inventory kamu.\n", id);
        return;
    }

    // Asumsikan Stack perut push int id obat
    push(&current_user->perut, id);

    char* nama_obat = list_obat.buffer[idx_obat].nama_obat;

    printf("Obat berhasil diminum! obat: %s\n", nama_obat);
}
