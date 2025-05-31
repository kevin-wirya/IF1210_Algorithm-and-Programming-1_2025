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
        printf("File %s tidak ditemukan.\n", path);
    }

    *userCount = 0;
    *capacity = INITIAL_CAPACITY;
    users->buffer = malloc(sizeof(User) * (*capacity)); // Alokasi buffer untuk ListDin users

    char line[MAX_LINE_LENGTH];
   
    while (fgets(line, sizeof(line), fuser)) {
         // Cek dan expand kapasitas jika perlu
        if (*userCount >= *capacity) {
            expandListDin(users);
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

        user.inventory.actualCapacity = 1;   
        user.inventory.arr = malloc(sizeof(Queue) * user.inventory.actualCapacity);
        for (int i = 0; i < user.inventory.actualCapacity; i++) {
            initQueue(&user.inventory.arr[i]);
        }

        initStack(&user.perut); 

        users->buffer[*userCount] = user;
        addToSet(usernameSet, user.username);
        (*userCount)++; 
    }

    fclose(fuser);
    users->nEff = *userCount;
}


/* Melakukan reset pada data User */
void resetUserData(User* user) {
    if (user == NULL) return;

    // Reset riwayat penyakit
    strcpy(user->riwayat_penyakit, "");

    // Reset stack perut
    while (!isEmptyStack(&user->perut)) {
        pop(&user->perut);
    }

    // Data medis diinisialisasi menjadi 0
    strcpy(user->riwayat_penyakit, "");
    user->suhu_tubuh = 0.0;
    user->tekanan_darah_sistolik = 0;
    user->tekanan_darah_diastolik = 0;
    user->detak_jantung = 0;
    user->saturasi_oksigen = 0.0;
    user->kadar_gula_darah = 0;
    user->berat_badan = 0.0;
    user->tinggi_badan = 0;
    user->kadar_kolesterol = 0;
    user->trombosit = 0;

    // Inisialisasi inventory kosong
    createInventory(&user->inventory);

    // Inisialisasi stack perut kosong
    initStack(&user->perut);
}

/* Melakukan print terhadap List Dinamik saat ini sesuai banyak user*/
void printUsers(ListDin* users, int userCount) {
    for (int i = 1; i < userCount; i++) {
        User user = users->buffer[i];
        if(strcmp(user.role, "pasien") == 0) {
            // Print data pasien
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
        } else {
            printf("%d;%s;%s;%s;;;;;;;;;;;\n",
            user.id,
            user.username,
            user.password,
            user.role);
        }
    }
}

/* Mencari lokasi User berdasarkan ID pada ListDIn.buffer */
User *findUserById(ListDin* users, int id) {
    for (int i = 0; i < users->nEff; i++) {
        if (users->buffer[i].id == id) {
            return &users->buffer[i]; 
        }
    }
    return NULL; 
}

/* Mencari nama berdasarkan ID */
char* findNameById(ListDin *users, int id) {
    for (int i = 0; i < users->nEff; i++) {
        if (users->buffer[i].id == id) {
            return users->buffer[i].username;
        }
    }
    return NULL;
}

/* Mencari ID berdasarkan nama */
int findIdByName(ListDin* users, char* name) {
    for (int i = 0; i < users->nEff; i++) {
        if (strcmp(users->buffer[i].username, name) == 0) {
            return users->buffer[i].id;
        }
    }
    return -1;  // Tidak ditemukan
}

/* Mencari indeks dari suatu User pada ListDin berdasarkan Id */
int findIndexById(ListDin users, int id) {
    for (int i = 0; i < users.nEff; i++) {
        if (users.buffer[i].id == id) return i;
    }
    return -1; // tidak ditemukan
}

/* Mencari indeks berdasarkan nama */
int findIndexByName(ListDin* users, char* name) {
    for (int i = 0; i < users->nEff; i++) {
        if (strcmp(users->buffer[i].username, name) == 0) {
            return i;  // indeks
        }
    }
    return -1;
}

// Melakukn print pada isi perut pasien
void printPerutPasien(User current_user, ListStatObat list_obat) {
    if(strcmp(current_user.role, "pasien") != 0) {
        printf("Hanya pasien yang dapat melihat isi perut. Kamu bukan pasien!\n");
        return;
    }   

    printf("Isi perut pasien ID %d (dari paling baru diminum):\n", current_user.id);

    if (isEmptyStack(&current_user.perut)) {
        printf("Isi perut kosong.\n");
        return;
    }

    // Cek apakah semua isi stack adalah 0
    boolean kosong = TRUE;
    for (int i = 0; i <= current_user.perut.top; i++) {
        if (current_user.perut.arr[i] != 0) {
            kosong = FALSE;
            break;
        }
    }

    if (kosong) {
        printf("  Isi perut kosong.\n");
        return;
    }

    // Kalau ada isi valid, cetak dari atas ke bawah
    for (int i = current_user.perut.top; i >= 0; i--) {
        int id = current_user.perut.arr[i];
        if (id != 0) {
            int idx = searchObatByID(list_obat, id);
            if (idx != -1) {
                printf("  ID: %d, Nama: %s\n", id, list_obat.buffer[idx].nama_obat);
            } else {
                printf("  ID: %d, Nama: Tidak ditemukan di daftar obat\n", id);
            }
        }
    }
}

void bersihkanPerut(Stack *perut) {
    Stack temp;
    initStack(&temp); 

    for (int i = 0; i <= perut->top; i++) {
        if (perut->arr[i] != 0) {
            push(&temp, perut->arr[i]);
        }
    }

    initStack(perut);

    for (int i = 0; i <= temp.top; i++) {
        push(perut, temp.arr[i]);
    }
}







