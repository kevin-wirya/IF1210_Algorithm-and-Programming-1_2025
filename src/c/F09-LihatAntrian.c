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
            if (peta->status_ruangan[i][j][0] != 0)
            {
                char *ruang = (char*)malloc(sizeof(char) * 51);
                ruang[0] ='\0';
                toCharacter(i,j,ruang);
                printf("%s %d %d\n",ruang, i, j);
                lihatRuangan(peta,ruang,*users);
            }
            
        }
        
    }
    
}

void toCharacter(int row, int col, char *ruang ){
    int rem = row % 26;
    row -= rem;
    char huruf = ('A' + rem);
    while (row >0)
    {
        int amount = row /26;
        if (amount > 26)
        {
            amount = 26;
        }
        huruf = 'A'+amount-1;
        strncat(ruang,&huruf,1);
        row -= amount * 26;
    }
    huruf = ('A' + rem);
    strncat(ruang, &huruf, 1 );
    char huruf2[14];
    sprintf(huruf2,"%d",col+1);
    int len = strlen(huruf2);
    strncat(ruang, huruf2, len );
}
