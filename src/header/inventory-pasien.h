#ifndef INVENTORY_PASIEN_H
#define INVENTORY_PASIEN_H
#include "common.h"
#include "user.h"

void createInventory(Inventory *arr);

void expandInventory(Inventory *arr, int idPasien);

int inventoryLength(Inventory *arr);

void printInventory(User u);

#endif