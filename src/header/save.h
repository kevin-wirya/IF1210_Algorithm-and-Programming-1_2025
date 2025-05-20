<<<<<<< HEAD
#ifndef OBAT_H
#define OBAT_H

#include "common.h"

void saveDataToCSV(ListDin* users, ListStatObat* list_obat, ListStatPenyakit* list_penyakit, ListStatObatPenyakit* list_obat_penyakit);

=======
#ifndef OBAT_H
#define OBAT_H

#include "common.h"

void saveDataToCSV(ListDin* users, ListStatObat* list_obat, const char* folderName);

>>>>>>> main
#endif