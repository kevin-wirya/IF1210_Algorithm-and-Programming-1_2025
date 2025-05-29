#ifndef INVENTORY_PASIEN_H
#define INVENTORY_PASIEN_H
#include "common.h"
#include "user.h"



/* Mmebentuk inventory kosong dengan kapasitas 100 */
void createInventory(Inventory *arr);

/* Memperluas kapasitas inventory */
void expandInventory(Inventory *arr, int idPasien);

/* Menghitung banyaknya obat dalam inventory */
int inventoryLength(Inventory *arr);

/* Melakukan print pada isi Inventory */
void printInventory(User u);

// Ambil obat dari queue inventory pasien
int getInventoryPasien(Inventory *inv, int idx);

#endif