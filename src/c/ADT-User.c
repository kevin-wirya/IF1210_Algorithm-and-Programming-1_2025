#include "common.h"

#define INITIAL_CAPACITY 10 // Kapasitas awal yang akan dialokasikan ke ListDin

/* I.S. l belum terdefinisi */
/* F.S. l terdefinisi dengan l.nEff = 0 dan l.capacity = 0*/
void createListDin(ListDin* l, int initialCapacity) {
    l->buffer = malloc(sizeof(User) * initialCapacity);
    l->nEff = 0;
    l->capacity = initialCapacity;
}

/* I.S. l terdefinisi*/
/* F.S. l.capacity diperbesar 2 kali lipat dan buffer diperbesar kembali*/
void expandListDin(ListDin* l) {
    l->capacity *= 2;
    l->buffer = realloc(l->buffer, sizeof(User) * l->capacity);
}

/* I.S> l terdefinisi */
/* F.S. Membebaskan memori l, l.nEff dan l.capacity menjadi 0*/
void deallocateListDin(ListDin* l) {
    free(l->buffer);
    l->nEff = 0;
    l->capacity = 0;
}

/* Memuat data pengguna dari file dan mengalokasikannya*/
void loadUsers(const char* path, ListDin* users, int* userCount, int* capacity, Set* usernameSet) {

    FILE* fuser = fopen(path, "r");


    // Pesan kesalahan yang ditampilkan jika file tidak ada
    if (!fuser) {
        exit(EXIT_FAILURE);
    }

    *userCount = 0;
    *capacity = INITIAL_CAPACITY;
    users->buffer = malloc(sizeof(User) * (*capacity)); // Alokasi buffer untuk ListDin users

    char line[MAX_LINE_LENGTH];
   
    while (fgets(line, sizeof(line), fuser)) {
         // Cek dan expand kapasitas jika perlu
        if (*userCount >= *capacity) {
            *capacity *= 2; // Capacity diperbesar 2 kali lipat
            users->buffer = realloc(users->buffer, sizeof(User) * (*capacity));
        }

        char fields[20][MAX_FIELD_LENGTH];
        parseline(line, fields, 20);
        

        User user;
        user.id = atoi(fields[0]);
        strcpy(user.username, fields[1]);
        strcpy(user.password, fields[2]);
        strcpy(user.role, fields[3]);
        strcpy(user.riwayat_penyakit, fields[4]);
        user.suhu_tubuh = atof(fields[5]);
        user.tekanan_darah_sistolik = atoi(fields[6]);
        user.tekanan_darah_diastolik = atoi(fields[7]);
        user.detak_jantung = atoi(fields[8]);
        user.saturasi_oksigen = atof(fields[9]);
        user.kadar_gula_darah = atoi(fields[10]);
        user.berat_badan = atof(fields[11]);
        user.tinggi_badan = atoi(fields[12]);
        user.kadar_kolesterol = atoi(fields[13]);
        user.trombosit = atoi(fields[14]);

        users->buffer[*userCount] = user;
        addToSet(usernameSet, user.username);
        (*userCount)++;
        
    }


    fclose(fuser);
    users->nEff = *userCount;
}

/* Melakukan print terhadap List Dinamik saat ini sesuai banyak user*/
void printUsers(ListDin* users, int userCount) {
    for (int i = 1; i < userCount; i++) {
        User user = users->buffer[i];
        printf("%d;%s;%s;%s;%s;%.1f;%d;%d;%d;%.1f;%d;%.1f;%d;%d;%d\n",
        user.id,
        user.username,
        user.password,
        user.role,
        user.riwayat_penyakit,
        user.suhu_tubuh,
        user.tekanan_darah_sistolik,
        user.tekanan_darah_diastolik,
        user.detak_jantung,
        user.saturasi_oksigen,
        user.kadar_gula_darah,
        user.berat_badan,
        user.tinggi_badan,
        user.kadar_kolesterol,
        user.trombosit);
       }
}

// char *findNameById(ListDin* users, int id){
//     for (int i = 0; i < users->nEff; i++)
//     {
//         if((*users).buffer[i].id == id){
//             return (*users).buffer[i].username;
//         }
//     }
//     return ("NAME_NOT_FOUND\n");
// }

void printPerutPasien(User u) {
    printf("Isi perut pasien ID %d (dari atas):\n", u.id);

    if (isEmptyStack(&u.perut)) {
        printf("  Isi perut kosong.\n");
        return;
    }

    // Cek apakah semua isi stack adalah 0
    boolean semuaKosong = TRUE;
    for (int i = 0; i <= u.perut.top; i++) {
        if (u.perut.arr[i] != 0) {
            semuaKosong = FALSE;
            break;
        }
    }

    if (semuaKosong) {
        printf("  Isi perut kosong.\n");
        return;
    }

    // Cetak isi stack seperti biasa
    for (int i = u.perut.top; i >= 0; i--) {
        printf("  %d\n", u.perut.arr[i]);
    }
}




