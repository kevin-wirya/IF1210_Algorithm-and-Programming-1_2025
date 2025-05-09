#include "denah.h"

void createDenah(Denah *peta){
    peta->kapasitas =3;
    peta->rows =4;
    peta->cols =4;
}

void lihatDenah(Denah peta){
    int row = peta.rows, col = peta.cols;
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

void lihatRuangan(Denah peta, char* ruang){
    int row = 0, col = 0;
    int len = strlen(ruang);
    for (int i = 0; i < len; i++)
    {
        int asciirep = (int) ruang[i];
        if (asciirep < 65)
        {
            
        }
        
    }
    
}

void ubahDenah(int row, int col, Denah *peta){

}

void pindahDokter(int awal, int akhir, Denah *peta){

}

void ubahKapasitas(Denah *peta, int newCap){
    peta->kapasitas = newCap;
}