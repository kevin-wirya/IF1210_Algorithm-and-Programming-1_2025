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

void antrianPasien(Denah peta, User current_user, ListDin list_user){
    int row = -1;
    int col = -1;
    int antrian = cariUserDiQueueRS(peta, current_user, &row, &col);
    if (antrian == -1){
        printf("Anda belum terdaftar dalam antrian checkup!\n");
        printf("Silahkan daftar terlebih dahulu dengan command DAFTAR_CHECKUP!\n");
    }
    else{
        char ruangan[10] = "";
        toCharacter(row, col, ruangan);
        int z = 20; //sementara sebelum fitur load konfig beres, merupakan kapasitas ruangan
        boolean found_in_ruangan = FALSE;
        for (int k = 2; k<z; ++k){
            if (peta.status_ruangan[row][col][k] == current_user.id){
                toCharacter(row, col, ruangan);
                found_in_ruangan = TRUE;
                break;
            }
        }
        if (!found_in_ruangan){
            const User *dokter = idDoktertoUser(list_user, peta.status_ruangan[row][col][0]);
            printf("Status antrian\n");
            printf("Dokter\t\t: %s\n", dokter->username);
            printf("Ruangan\t\t: %s\n", ruangan);
            printf("Posisi antrian\t: %d dari %d\n", antrian, lengthQueue(&peta.antrian_ruangan[row][col]));
        }
        else{
            printf("Anda sedang dalam ruangan dokter!\n");
        }
    }
}