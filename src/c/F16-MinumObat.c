#include "common.h"

void minumObat(User* current_user, ListStatObat list_obat) {
    if (current_user == NULL) {
        printf("Kamu harus login terlebih dahulu.\n");
        return;
    }

    if (strcmp(current_user->role, "pasien") != 0) {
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

    // Menampilkan daftar obat
    printf("\n============ DAFTAR OBAT ============\n");

    Node* node = inv->head;
    int count = 1;
    while (node != NULL) {
        int idx_obat = searchObatByID(list_obat, node->value);
        if (idx_obat != -1) {
            printf("%d. %s\n", count, list_obat.buffer[idx_obat].nama_obat);
        } else {
            printf("%d. <Obat tidak dikenal>\n", count);
        }
        count++;
        node = node->next;
    }

    if (count == 1) {
        printf("Tidak ada obat di inventory.\n");
        return;
    }

    printf("\nPilih obat untuk diminum: ");
    int pilihan;
    scanf("%d", &pilihan);

    if (pilihan <= 0 || pilihan >= count) {
        printf("\nPilihan nomor tidak tersedia!\n");
        return;
    }

    // Ambil obat ke-pilihan dari queue
    Node* prev = NULL;
    node = inv->head;
    for (int i = 1; i < pilihan; i++) {
        prev = node;
        node = node->next;
    }

    int id_obat = node->value;
    int idx_obat = searchObatByID(list_obat, id_obat);
    char* nama_obat = (idx_obat != -1) ? list_obat.buffer[idx_obat].nama_obat : "<Obat tidak dikenal>";

    // Hapus node dari queue
    if (prev == NULL) {
        // Obat ada di head
        dequeue(inv);
    } else {
        prev->next = node->next;
        if (node == inv->tail) {
            inv->tail = prev;
        }
        free(node);
    }

    // Masukkan ke stack perut
    push(&current_user->perut, id_obat);

    printf("\nGLEKGLEKGLEK... %s berhasil diminum!!!\n", nama_obat);
}

