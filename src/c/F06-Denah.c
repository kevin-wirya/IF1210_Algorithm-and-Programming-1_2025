#include "common.h"

void createDenah(Denah *peta){
    peta->kapasitas =3;
    peta->rows =4;
    peta->cols =4;
    
    for (int i = 0; i < peta->rows; i++)
    {
        for (int j = 0; j < peta->cols; j++)
        {
            peta->status_ruangan[i][j][0] = 0;
            initqueue(&peta->antrian_ruangan[i][j]);
        }
    }
}

void lihatDenah(Denah *peta){
    int row = peta->rows, col = peta->cols;
    for (int i = 1; i <= col; i++)
    {
        printf("     %d",i);
    }
    printf("\n");
    for (int i = 0; i < row; i++)
    {
        for (int j = 0; j < col; j++)
        {
            if (j == 0)
            {
                printf("  +-----+");
            }else
            {
                printf("-----+");
            }
            if (j == col-1)
            {
                printf("\n");
            }
            
            
        }
        printf("%c |", 'A' +i);
        for (int j = 1; j <= col; j++)
        {
            printf(" %c%d  |", 'A'+i,j);
            if (j == col)
            {
                printf("\n");
            }
        }
        if (i == row -1)
        {
            for (int j = 0; j < col; j++)
        {
            if (j == 0 )
            {
                printf("  +-----+");
            }else
            {
                printf("-----+");
            }
            if (j == col-1)
            {
                printf("\n");
            }
            
            
        }
        }
    }
    
}

void lihatRuangan(Denah *peta, char* tofind, ListDin users){
    int row = 0, col = 0;
    int len = strlen(tofind);
    for (int i = 0; i < len; i++)
    {
        int asciirep = (int) tofind[i];
        if (asciirep < 65)
        {
            col = atoi(tofind+i);
            break;
        }else
        {
            row += ((int)tofind[i]) - 65;
        }
    }
    if (row > peta->rows || col > peta->cols)
    {
        printf("Ruangan berada di luar ukuran denah\n");
        char action[50];
        printf("Masukkan lagi kode ruangan yang ingin dilihat\n");
        scanf("%s", action);
        lihatRuangan(peta,action,users);
    }
    
    int idDokter = peta->status_ruangan[row][col][1];
    int banyakPasien = peta->status_ruangan[row][col][2];
    printf("--- Detail Ruangan %s ---\n",tofind);
    printf("Kapasitas   : %d\n",peta->kapasitas);
    if (idDokter == 0)
    {
        printf("Dokter      : -\n");
    }else{
        printf("Dokter      : %s\n",users.buffer[idDokter+1].username);
    }
    printf("Pasien di dalam ruangan:\n");
    if (banyakPasien ==0)
    {
        printf("  Tidak ada pasien di dalam ruangan saat ini.\n");
    }else
    {
        for (int i = 3; i < banyakPasien+3 ;i++)
        {
            int idPasien = peta->status_ruangan[row][col][i];
            printf("  %d. %s",i-2,users.buffer[idPasien+1].username);
        }
        
    }
}

void ubahDenah(int row, int col, Denah *peta){
    //TODO : UNTUK DENAH DINAMIS
}

void pindahDokter(int awal, int akhir, Denah *peta){
    //TODO : UNTUK DENAH DINAMIS
}

void ubahKapasitas(Denah *peta, int newCap){
    peta->kapasitas = newCap;
}