#include "common.h"
void createDenah(Denah *peta){
    peta->capacitystatuspasien = 100;
    peta->maxIDpasien =-1;
    peta->kapasitas_ruangan =3;
    peta->kapasitas_antrian = 5;
    peta->rows =20; // ukuran array sesuai dengan perintah oleh command program
    peta->cols =20;
    peta->maxcol = 20; // total ukuran array sesuai dengan alokasi memori array pada saat ini
    peta->maxrow = 20;

    peta->status_ruangan = (int**)malloc(peta->maxrow * sizeof(int*));
    for (int i = 0; i < peta->maxrow; i++) {
    peta->status_ruangan[i] = (int *)malloc(peta->maxcol * sizeof(int ));
    peta->status_pasien = (int*)malloc(100 * sizeof(int));
    for (int i = 0; i < 100; i++)
    {
        peta->status_pasien[i] = 0;
    }
    
    
    }

    peta->antrian_ruangan = (Queue**)malloc(peta->maxrow * sizeof(Queue*));
    for (int i = 0; i < peta->maxrow; i++) {
        peta->antrian_ruangan[i] = (Queue *)malloc(peta->maxcol * sizeof(Queue ));
    }

    peta->dalam_ruangan = (Queue**)malloc(peta->maxrow * sizeof(Queue*));
    for (int i = 0; i < peta->maxrow; i++) {
        peta->dalam_ruangan[i] = (Queue *)malloc(peta->maxcol * sizeof(Queue ));
    }
    for (int i = 0; i < peta->rows; i++)
    {
        for (int j = 0; j < peta->cols; j++)
        {
            peta->status_ruangan[i][j] = 0;
            initQueue(&peta->antrian_ruangan[i][j]);
            initQueue(&peta->dalam_ruangan[i][j]);
        }
    }
    createInventory(&peta->inv);
    printf("jalan3\n");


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
        for (int j = 1; j <= col; j++) // LOOP 1
        {
            int amount = 0, divisor = 10;
            while (TRUE)
            {
                if (j/divisor >= 1)
                {
                    amount++;
                }else
                {
                    break;
                }
                divisor *= 10;
            }
            if (j == 1 )
            {
                for (int k = 0; k < rep2; k++)
                {
                    printf(" ");
                }
                printf("  +-----");
                for (int k = 0; k < rep2; k++)
                {
                    printf("-");
                }
                for (int k = 0; k < (amount)*2; k++)
                {
                    printf("-");
                }
                printf("+");
            }else
            {
                for (int k = 0; k < rep2; k++)
                {
                    printf("-");
                }
                for (int k = 0; k < (amount)*2; k++)
                {
                    printf("-");
                }
                printf("-----+");
            }
            if (j == col)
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
            int amount = 0, divisor = 10;
            while (TRUE)
            {
                if (j/divisor >= 1)
                {
                    amount++;
                }else
                {
                    break;
                }
                divisor *= 10;
            }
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
            for (int k = 0; k < amount; k++)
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
            for (int j = 1; j <= col; j++)
        {
            int amount = 0, divisor = 10;
            while (TRUE)
            {
                if (j/divisor >= 1)
                {
                    amount++;
                }else
                {
                    break;
                }
                divisor *= 10;
            }
            if (j == 1 )
            {      
                for (int k = 0; k < rep2; k++)
                {
                    printf(" ");
                }
                printf("  +-----");
                for (int k = 0; k < rep2; k++)
                {
                    printf("-");
                }
                for (int k = 0; k < (amount)*2; k++)
                {
                    printf("-");
                }
                printf("+");
            }else
            {
                for (int k = 0; k < rep2; k++)
                {
                    printf("-");
                }
                for (int k = 0; k < (amount)*2; k++)
                {
                    printf("-");
                }
                printf("-----+");
            }
            if (j == col)
            {
                printf("\n");
            }
        }
        }
    }
    
    printf("\n");
}

void idDoktertoRuangan(int id_dokter, Denah peta, int *row, int *col){
    for (int i = 0; i<peta.rows; ++i){
        for (int j = 0; j<peta.cols; ++j){
            if (peta.status_ruangan[i][j] == id_dokter){
                *row = i;
                *col = j;
                return;
            }
        }
    }
}

int banyakPasienDiRuangan(Denah d, int row, int col) {
    int count = 0;
    Node *cur = d.dalam_ruangan[row][col].head;
    while (cur != NULL) {
        count++;
        cur = cur->next;
    }
    return count;
}

User getUserById(ListDin users, int id) {
    for (int i = 0; i < users.nEff; i++) {
        if (users.buffer[i].id == id) {
            return users.buffer[i];
        }
    }
    // Jika tidak ditemukan, buat user kosong agar tidak crash
    User emptyUser = {0};
    return emptyUser;
}

void lihatRuangan(Denah *peta, char* tofind, ListDin users) {
    int row = 0, col = 0;
    ToInteger(&row, &col, tofind);

    if (row > peta->rows || col > peta->cols) {
        printf("Ruangan berada di luar ukuran denah\n");
        char action[50];
        printf("Masukkan lagi kode ruangan yang ingin dilihat\n");
        scanf("%s", action);
        lihatRuangan(peta, action, users);
        return;
    }

    int idDokter = peta->status_ruangan[row - 1][col - 1];

    printf("===================== %s ====================\n", tofind);
    printf("Kapasitas   : %d\n", peta->kapasitas_ruangan);

    // Tampilkan dokter
    if (idDokter == 0) {
        printf("Dokter      : -\n");
    } else {
        User dokter = getUserById(users, idDokter);
        if (dokter.id != 0) { // asumsikan id 0 artinya user tidak ditemukan
            printf("Dokter      : %s\n", dokter.username);
        } else {
            printf("Dokter      : (tidak ditemukan)\n");
        }
    }

    // Tampilkan pasien di dalam ruangan
    printf("Pasien di dalam ruangan:\n");
    Node *cur = peta->dalam_ruangan[row - 1][col - 1].head;
    int counter = 1;
    while (cur != NULL) {
        User u = getUserById(users, cur->value);
        if (u.id != 0) {
            printf("%d. %s\n", counter++, u.username);
        }
        cur = cur->next;
    }
    if (counter == 1) {
        printf("   Tidak ada pasien di dalam ruangan saat ini.\n");
    }

    // Tampilkan pasien di antrian
    printf("Pasien di antrian:\n");
    cur = peta->antrian_ruangan[row - 1][col - 1].head;
    counter = 1;
    while (cur != NULL) {
        User u = getUserById(users, cur->value);
        if (u.id != 0) {
            printf("%d. %s\n", counter++, u.username);
        }
        cur = cur->next;
    }
    if (counter == 1) {
        printf("   Tidak ada pasien di antrian saat ini.\n");
    }

    printf("\n");
}


void ubahDenah(Denah *peta, User* currentuser){
    if (currentuser == NULL)
    {
        printf("Login terlebih dahulu!\n");
        return;
    }

    if (strcmp(currentuser->role, "manager") != 0 )
    {
        printf("Pengubahan denah hanya bisa dilakukan oleh manager!\n");
        return;
    }
    int row, col;
    printf("Masukkan ukuran baru\n");
    scanf("%d %d",&row,&col);
    if (row < 1 || col <1)
    {
        printf("Ukuran tidak bisa lebih kecil dari 1\n");
        return;
    }
    for (int i = 0; i < peta->rows ; i++)
    {
        for (int j = 0; j < peta->cols; j++)
        {
            if (peta->status_ruangan[i][j] != 0 &&(j > col-1 || i > row-1))
            {
                char ruang[50];
                toCharacter(i+1,j+1,ruang);
                printf("Tidak dapat mengubah ukuran denah. Ruangan %s masih ditempati. Silakan pindahkan dokter terlebih dahulu.\n",ruang);
                return;
            }
        }
    }
    if (row > peta->maxrow|| col > peta->maxcol)
    {
        int x= peta->maxrow,y = peta->maxcol;
        if (row > peta->maxrow)
        {
            x = row*2;
            peta->maxrow = x;
        }
        if (col > peta->maxcol)
        {
            y = col*2;
            peta->maxcol = y;
        }
        resizePeta(peta,x,y,peta->capacitystatuspasien);
    }
    peta->rows = row;
    peta->cols = col;
    
}

void ubahKapasitas(Denah *peta, User* currentuser){
    if (currentuser == NULL)
    {
        printf("Login terlebih dahulu!\n");
        return;
    }

    if (strcmp(currentuser->role, "manager") != 0 )
    {
        printf("Pengubahan denah hanya bisa dilakukan oleh manager!\n");
        return;
    }
    int newCap;
    printf("Masukkan Kapasitas denah yang baru\n");
    scanf("%d",&newCap);
    peta->kapasitas_ruangan = newCap;
}

void pindahDokter(Denah *peta, User* currentuser){
    if (currentuser == NULL)
    {
        printf("Login terlebih dahulu!\n");
        return;
    }

    if (strcmp(currentuser->role, "manager") != 0 )
    {
        printf("Pemindahan dokter hanya bisa dilakukan oleh manager!\n");
        return;
    }
    char tofind[50];
    printf("Masukkan Kode Ruangan Dari dokter yang ingin dipindahkan\n");
    scanf("%s",tofind);
    int row = 0, col = 0,row2 =0, col2 = 0;
    char actions[50];
    ToInteger(&row,&col,tofind);
    if (peta->status_ruangan[row-1][col-1] == 0)
    {
        printf("Pemindahan gagal. Ruangan %s Kosong.\n",tofind);
        return;
    }
    printf("Masukkan Kode Ruangan baru.\n");
    scanf("%s",actions);
    ToInteger(&row2,&col2,actions);
    if (peta->status_ruangan[row2-1][col2-1] != 0)
    {
        printf("Pemindahan gagal. Ruangan %s Sudah Ditempati.\n",actions);
        return;
    }
    peta->status_ruangan[row2-1][col2-1] =  peta->status_ruangan[row-1][col-1];// pindahkan dokter
    peta->status_ruangan[row-1][col-1] = 0; // ruangan menjadi tidak aktif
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

int cariUserDiAntrianRuangan(Denah peta, int id, int *row, int *col){ //-1 jika tidak ada user dengan id di queue, jika ada, kembalikan posisi di queue, base 0: UNTUK antrian_ruangan
    int temp = -1;
    for (int i = 0; i<peta.rows; ++i){
        for (int j = 0; j<peta.cols; ++j){
            temp = findQueuePosition(peta.antrian_ruangan[i][j], id);
            if (temp!= -1){
                *row = i;
                *col = j;
                return temp;
            }
        }
    }
    return -1;
}

int cariUserDiDalamRuangan(Denah peta, int id, int *row, int *col){ //-1 jika tidak ada user dengan id di queue, jika ada, kembalikan posisi di queue, base 0: UNTUK dalam_ruangan
    int temp = -1;
    for (int i = 0; i<peta.rows; ++i){
        for (int j = 0; j<peta.cols; ++j){
            temp = findQueuePosition(peta.dalam_ruangan[i][j], id);
            if (temp!= -1){
                *row = i;
                *col = j;
                return temp;
            }
        }
    }
    return -1;
}

void resizePeta(Denah *peta,int x, int y ,int z){
    peta->status_ruangan = (int**)realloc(peta->status_ruangan ,x * sizeof(int*));
    for (int i = 0; i < x; i++) {
        int *new_row = (int *)realloc(peta->status_ruangan[i], y * sizeof(int ));
        if (!new_row) {
            perror("Gagal Realloc baris status_ruangan\n");
            exit(1);
        }
        peta->status_ruangan[i] = new_row;
    }


    Queue **new_antrian = (Queue **)realloc(peta->antrian_ruangan, x * sizeof(Queue *));
    if (!new_antrian) {
        perror("Realloc  Antrian Gagal\n");
        exit(1);
    }
    peta->antrian_ruangan = new_antrian;
    for (int i = 0; i < x; i++) {
        Queue *new_row = (Queue *)realloc(peta->antrian_ruangan[i], y * sizeof(Queue));
        if (!new_row) {
            perror("Realloc  Antrian Gagal\n");
            exit(1);
        }
        peta->antrian_ruangan[i] = new_row;
    }

    new_antrian = (Queue **)realloc(peta->dalam_ruangan, x * sizeof(Queue *));
    if (!new_antrian) {
        perror("Realloc  Antrian dalam ruangan Gagal\n");
        exit(1);
    }
    peta->dalam_ruangan = new_antrian;
    for (int i = 0; i < x; i++) {
        Queue *new_row = (Queue *)realloc(peta->dalam_ruangan[i], y * sizeof(Queue));
        if (!new_row) {
            perror("Realloc  Antrian dalam ruangan Gagal\n");
            exit(1);
        }
        peta->dalam_ruangan[i] = new_row;
    }
    peta->status_pasien = (int*)realloc(peta->status_pasien,z * sizeof(int));
    peta->capacitystatuspasien = z;
    for (int i = peta->maxIDpasien+1; i < peta->capacitystatuspasien; i++)
    {
        peta->status_pasien[i] = 0;
    }
    
    
    for (int i = peta->rows; i < x; i++)
    {
        for (int j = peta->cols; j < y; j++)
        {
            peta->status_ruangan[i][j]= 0;
            initQueue(&peta->antrian_ruangan[i][j]);
            initQueue(&peta->dalam_ruangan[i][j]);
        }
        
    }
}