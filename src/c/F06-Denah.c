#include "common.h"

void createDenah(Denah *peta){
    int x = 100, y = 100, z = 100;
    peta->curdynamicsize = 100;
    peta->kapasitas =3;
    peta->rows =100;
    peta->cols =100;
    peta->status_ruangan = (int***)malloc(x * sizeof(int**));
    for (int i = 0; i < x; i++) {
    peta->status_ruangan[i] = (int **)malloc(y * sizeof(int *));
    for (int j = 0; j < y; j++) {
        peta->status_ruangan[i][j] = (int *)malloc(z * sizeof(int));
    }
    }

    peta->antrian_ruangan = (Queue**)malloc(x * sizeof(Queue*));
    for (int i = 0; i < x; i++) {
        peta->antrian_ruangan[i] = (Queue *)malloc(y * sizeof(Queue ));
    }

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
    int rep2 =0;
    for (int i = 0; i < row; i++)
    {   
        for (int j = 0; j < col; j++) // LOOP 1
        {
            if (j == 0 )
            {
                for (int k = 0; k < rep2; k++)
                {
                    printf(" ");
                }
                printf("  +-----");
                for (int k = 0; k < rep2*2; k++)
                {
                    printf("-");
                }
                printf("+");
            }else
            {
                for (int k = 0; k < rep2*2; k++)
                {
                    printf("-");
                }
                printf("-----+");
            }
            if (j == col-1)
            {
                printf("\n");
            }
            
            
        }
        rep2 = 0;
        int morethan26 = i;
        char ruang[50] = "";
        int rem =  morethan26 % 26;
        morethan26 -= rem;
        while (morethan26 >= 26)
        {
            int amount = morethan26/26;
            if (amount > 26)
            {
                amount = 26;
            }
            char huruf = ('A' +amount -1);
            strncat(ruang, &huruf,1);
            morethan26 -= 26 * amount ;
            rep2++;
        }
        char huruf2 = ('A' + rem);
        strncat(ruang, &huruf2, 1 );
        printf("%s |", ruang);

        for (int j = 1; j <= col; j++) // LOOP 2
        {
            if (rep2 == 0)
            {
                printf(" ");
            }
            for (int k = 0; k < rep2; k++)
                {
                    printf(" ");
                }
            printf("%s%d ",ruang,j);

            if (rep2 == 0)
            {
                printf(" ");
            }

            for (int k = 0; k < rep2; k++)
                {
                    printf(" ");
                }

            printf("|");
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
                for (int k = 0; k < rep2; k++)
                {
                    printf(" ");
                }
                printf("  +-----");
                for (int k = 0; k < rep2*2; k++)
                {
                    printf("-");
                }
                printf("+");
            }else
            {
                for (int k = 0; k < rep2*2; k++)
                {
                    printf("-");
                }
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
    ToInteger(&row,&col,tofind);
    if (row > peta->rows || col > peta->cols)
    {
        printf("Ruangan berada di luar ukuran denah\n");
        char action[50];
        printf("Masukkan lagi kode ruangan yang ingin dilihat\n");
        scanf("%s", action);
        lihatRuangan(peta,action,users);
    }
    
    int idDokter = peta->status_ruangan[row-1][col-1][1];
    int banyakPasien = peta->status_ruangan[row-1][col-1][2];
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
    for (int i = row; i < peta->rows ; i++)
    {
        for (int j = col; j < peta->cols; j++)
        {
            if (peta->status_ruangan[i][j][0] == 1 )
            {
                printf("Tidak dapat mengubah ukuran denah. Ruangan %c%d masih ditempati. Silakan pindahkan dokter terlebih dahulu.\n",((char)i+65),j+1);
                return;
            }
        }
    }
    if (row > peta->curdynamicsize || col > peta->curdynamicsize)
    {
        int size = peta->curdynamicsize * 2; // dynamic size diperbesar 2 kali lipat
        peta->status_ruangan = (int***)realloc(peta->status_ruangan ,size * sizeof(int**));
        for (int i = 0; i < size; i++) {
            peta->status_ruangan[i] = (int **)realloc(peta->status_ruangan[i] ,size * sizeof(int *));
        for (int j = 0; j < size; j++) {
            peta->status_ruangan[i][j] = (int *)realloc(peta->status_ruangan[i][j] ,size *  sizeof(int));
        }
        }

        peta->antrian_ruangan = (Queue**)realloc(peta->antrian_ruangan,size * sizeof(Queue*));
        for (int i = 0; i < size; i++) {
            peta->antrian_ruangan[i] = (Queue *)realloc(peta->antrian_ruangan[i],size * sizeof(Queue ));
        }
        for (int i = size/2; i < size; i++)
    {
        for (int j = size/2; j < size; j++)
        {
            peta->status_ruangan[i][j][0] = 0;
            initqueue(&peta->antrian_ruangan[i][j]);
        }
    }
    }
    peta->rows = row;
    peta->cols = col;
    
}

void ubahKapasitas(Denah *peta, int newCap){
    peta->kapasitas = newCap;
}

void pindahDokter(Denah *peta, char* tofind){
    int row = 0, col = 0,row2 =0, col2 = 0;
    char actions[50];
    ToInteger(&row,&col,tofind);
    if (peta->status_ruangan[row-1][col-1][0] == 0)
    {
        printf("Pemindahan gagal. Ruangan %s Kosong.\n",tofind);
        return;
    }
    printf("Masukkan Kode Ruangan baru.");
    scanf("%s",actions);
    ToInteger(&row2,&col2,actions);
    if (peta->status_ruangan[row-1][col-1][0] == 1)
    {
        printf("Pemindahan gagal. Ruangan %s Sudah Ditempati.\n",tofind);
        return;
    }
    peta->status_ruangan[row2-1][col2-1][0] = 1; // ubah status ruangan menjadi aktif
    peta->status_ruangan[row-1][col-1][0] = 0; // menjadi tidak aktif
    peta->status_ruangan[row2-1][col2-1][1] =  peta->status_ruangan[row-1][col-1][1];
}

void ToInteger(int *row, int*col, char* tofind){
    int len = strlen(tofind);
    int lastrep = 0;
    for (int i = 0; i < len; i++)
    {
        int asciirep = (int) tofind[i];
        if (asciirep < 65)
        {
            *row += lastrep;
            *col = atoi(tofind+i);
            break;
        }else
        {
            if (i == 0)
            {
                lastrep =((int)tofind[i]) - 64;
            }else
            {
                *row += lastrep * 26;
                lastrep =((int)tofind[i]) - 64;
            }
        }
    }
}