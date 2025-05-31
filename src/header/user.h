#ifndef USER_H
#define USER_H

#include "common.h"

#define MAX_LINE_LENGTH 512
#define MAX_USERNAME_LENGTH 50
#define MAX_PASSWORD_LENGTH 50
#define MAX_ROLE_LENGTH 20
#define MAX_RIWAYAT_LENGTH 100

// Tipe data bentukan Inventory
typedef struct {
    Queue* arr;
    int actualCapacity;
} Inventory;

// Tipe data bentukan User
typedef struct {
    int id;
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    char role[MAX_ROLE_LENGTH];
    char riwayat_penyakit[MAX_RIWAYAT_LENGTH];
    float suhu_tubuh;
    int tekanan_darah_sistolik;
    int tekanan_darah_diastolik;
    int detak_jantung;
    float saturasi_oksigen;
    int kadar_gula_darah;
    float berat_badan;
    int tinggi_badan;
    int kadar_kolesterol;
    int trombosit;
    Inventory inventory;
    Stack perut;
} User;

// Definisi ListDin yang menggunakan tipe User
typedef struct {
    User* buffer;  // Buffer untuk menyimpan User
    int nEff;      // Jumlah elemen yang efektif
    int capacity;  // Kapasitas dari ListDin
} ListDin;

/* Membentuk ListDin kosong */ 
void createListDin(ListDin* l, int initialCapacity);

/* Memperluas kapasitas ListDin */ 
void expandListDin(ListDin* l);

/* Membebaskan memori untuk ListDin */
void deallocateListDin(ListDin* l);

/* Memuat data pengguna dari file dan mengalokasikannya */
void loadUsers(const char* filename, ListDin* users, int* userCount, int* capacity, Set* usernameSet);

/* Melakukan reset pada data User */
void resetUserData(User* user);

/* Mencari User berdasarkan ID */
User* findUserById(ListDin* users, int id);

/* Mencari nama User melalui ID */
char* findNameById(ListDin *users, int id);

/* Mencari ID berdasarkan nama */
int findIdByName(ListDin* users, char* name);

/* Mencari indeks dari suatu User pada ListDin berdasarkan Id */
int findIndexById(ListDin users, int id);

/* Mencari indeks berdasarkan nama */
int findIndexByName(ListDin* users, char* name);

/* Melakukan print pada isi obat yang telah dikonsumsi pasien */ 
void printPerutPasien(User u, ListStatObat list_obat);

/* Melakukan print terhadap List Dinamik saat ini sesuai banyak user */
void printUsers(ListDin* users, int userCount);

/* Bersihkan isi perut pasien */
void bersihkanPerut(Stack *perut);
#endif
