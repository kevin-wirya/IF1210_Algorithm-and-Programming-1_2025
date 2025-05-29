#include "common.h"

void lihatSemuaAntrian(Denah *peta, ListDin *users, User* currentuser){

    if (currentuser == NULL)
    {
        printf("Login terlebih dahulu!\n");
        return;
    }

    if (strcmp(currentuser->role, "manager") != 0 )
    {
        printf("Aksi hanya bisa dilakukan oleh manager!\n");
        return;
    }


    int row = peta->rows, col = peta->cols;
    for (int i = 0; i < row; i++)
    {
        for (int j = 0; j < col; j++)
        {
            if (peta->status_ruangan[i][j] != 0)
            {
                char *ruang = (char*)malloc(sizeof(char) * 51);
                ruang[0] ='\0';
                toCharacter(i,j,ruang);
                lihatRuangan(peta,ruang,*users);
            }
            
        }
        
    }
    
}

void toCharacter(int row, int col, char *ruang) {
    ruang[0] = '\0';  // Reset string ruang agar tidak terjadi concat dari pemanggilan sebelumnya

    // Konversi row ke huruf: A, B, ..., Z, AA, AB, ...
    char huruf[10];
    int tempRow = row;
    int i = 0;

    while (tempRow >= 0) {
        huruf[i++] = 'A' + (tempRow % 26);
        tempRow = tempRow / 26 - 1;
    }

    // Balik string huruf karena kita simpan dari belakang
    for (int j = i - 1; j >= 0; j--) {
        strncat(ruang, &huruf[j], 1);
    }

    // Tambahkan angka dari kolom
    char angka[12];
    sprintf(angka, "%d", col + 1);
    strcat(ruang, angka);
}

