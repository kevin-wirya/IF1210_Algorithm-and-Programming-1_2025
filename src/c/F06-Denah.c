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
        printf("  ");
        for (int j = 0; j < col; j++)
        {
            if (j == 0)
            {
                printf("+-----+");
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
        
    }
    
}

void lihatRuangan(Denah *peta, char* tofind){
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
            row += ((int)tofind[i]) - 64;
        }
    }
    int status = peta->status_ruangan[row][col][0];
    int id_dokter = peta->status_ruangan[row][col][1];
    int banyakpasien = peta->status_ruangan[row][col][2];
    printf("--- Detail Ruangan %s ---\n",tofind);
    printf("Kapasitas   : %d\n",peta->kapasitas);
    if (id_dokter == 0)
    {
        printf("Dokter      : -");
    }else{
        printf("Dokter      : %d\n",id_dokter);
    }
    printf("Pasien di dalam ruangan:\n");
    if (banyakpasien ==0)
    {
        printf("  Tidak ada pasien di dalam ruangan saat ini.\n");
    }else
    {
        for (int i = 3; i < banyakpasien+3 ;i++)
        {
            printf("  %d. %d",i-2,peta->status_ruangan[row][col][i]);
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