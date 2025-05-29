#ifndef USER_H
#define USER_H

#include "common.h"
#include "inventory-pasien.h"

#define MAX_LINE_LENGTH 512
#define MAX_USERNAME_LENGTH 50
#define MAX_PASSWORD_LENGTH 50
#define MAX_ROLE_LENGTH 20
#define MAX_RIWAYAT_LENGTH 100

typedef struct 
{
    Queue* arr;
    int actualCapacity;
}Inventory;

// Definisi struktur User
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

void createListDin(ListDin* l, int initialCapacity);
void expandListDin(ListDin* l);
void deallocateListDin(ListDin* l);

/* Memuat data pengguna dari file dan mengalokasikannya*/
void loadUsers(const char* filename, ListDin* users, int* userCount, int* capacity, Set* usernameSet);

/* Melakukan print terhadap List Dinamik saat ini sesuai banyak user*/
void printUsers(ListDin* users, int userCount);

/* Menyimpan data user ke file eksternal */
void saveUsersToCSV(ListDin* users, const char* folderName);

// char *findNameById(ListDin* users, int id);

void printPerutPasien(User u);

int inventoryLength(Inventory *arr);


#endif
