#include "common.h"


int cariUserDiQueueRS(Denah peta, User current_user, int *row, int *col){
    int temp = -1;
    for (int i = 0; i<peta.rows; ++i){
        for (int j = 0; j<peta.cols; ++j){
            temp = findQueuePosition(peta.antrian_ruangan[i][j], current_user.id);
            if (temp!= -1){
                *row = i;
                *col = j;
                return temp;
            }
        }
    }
    return -1;
}

User* idDoktertoUser(ListDin list_user, int id){
    for (int i = 1; i< list_user.nEff; ++i){
        if (list_user.buffer[i].id == id){
            return &list_user.buffer[i];
        }
    }
    printf("Tidak ada dokter dengan id %d!\n", id);
    return NULL;
}

void antrianPasien(Denah peta, ListDin list_user, User** current_user) {
    if (*current_user == NULL) {
        printf("Anda belum login!\n");
        return;
    }

    if (strcmp((*current_user)->role, "pasien") != 0) {
        printf("Anda bukan Pasien, %s!\n", (*current_user)->username);
        return;
    }

    int row = -1;
    int col = -1;
    int antrian = cariUserDiAntrianRuangan(peta, (*current_user)->id, &row, &col);
    if (antrian == -1){
        int antrian_ruangan = cariUserDiDalamRuangan(peta, (*current_user)->id, &row, &col);
        if (antrian_ruangan != -1){
            printf("Anda sedang dalam ruangan dokter!\n");
        }
        else{
            printf("Anda belum terdaftar dalam antrian checkup!\n");
            printf("Silahkan daftar terlebih dahulu dengan command DAFTAR_CHECKUP!\n");
        }
    }
    else{
        char ruangan[10] = "";
        toCharacter(row, col, ruangan);
        const User *dokter = idDoktertoUser(list_user, peta.status_ruangan[row][col]);
        printf("Status antrian\n");
        printf("Dokter\t\t: %s\n", dokter->username);
        printf("Ruangan\t\t: %s\n", ruangan);
        printf("Posisi antrian\t: %d dari %d\n", antrian, lengthQueue(&peta.antrian_ruangan[row][col]));
    }
}