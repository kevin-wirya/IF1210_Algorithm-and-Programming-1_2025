#include "common.h"

#define TOP(s) ((s).arr[(s).top])

void minumPenawar(User* current_user, ListStatObat list_obat) {
    if (current_user == NULL) {
        printf("Kamu harus login terlebih dahulu.\n");
        return;
    }

    if (strcmp(current_user->role, "pasien") != 0) {
        printf("Hey, kamu bukan pasien!\n");
        return;
    }

    if (isEmptyStack(&current_user->perut)) {
        printf("Perut kosong! Belum ada obat yang diminum.\n");
        return;
    }

    int top = current_user->perut.top;
    int id_obat = current_user->perut.arr[top];

    int idx_obat = searchObatByID(list_obat, id_obat);

    if (idx_obat == -1) {
        printf("Obat tidak dikenali! Mengeluarkan dari perut dan mengembalikan ke inventory.\n");
    } else {
        char* nama_obat = list_obat.buffer[idx_obat].nama_obat;
        printf("Obat keluar dan kembali ke inventory!Obat: %s\n", nama_obat);
    }

    enqueue(&current_user->inventory.arr[0], id_obat);
    pop(&current_user->perut);
}
