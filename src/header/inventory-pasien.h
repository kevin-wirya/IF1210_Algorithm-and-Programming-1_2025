#ifndef INVENTORY_PASIEN_H
#define INVENTORY_PASIEN_H
#include "common.h"

typedef struct 
{
    Queue* arr;
    int actualCapacity;
}Inventory;

void createInventory(Inventory *arr);

void expandInventory(Inventory *arr, int idPasien);

int inventoryLength(Inventory *arr);

void printInventory(Inventory *arr, int idPasien, ListStatObat* list_obat);

#endif