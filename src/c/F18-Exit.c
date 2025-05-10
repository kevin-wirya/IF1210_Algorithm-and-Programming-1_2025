#include "common.h"

/* Exit pengguna */
void EXIT() {

  char choice;
  
  do {
    printf("Apakah Anda mau melakukan penyimpanan file yang sudah diubah? (y/n)");
    scanf("%s", choice);
  } while (choice != 'Y' || choice != 'y' || choice != 'N' || choice != 'n');

  if (choice == 'Y' || choice == 'y') {
    save();
    exit();
  } else if (choice == 'N' || choice 'n') {
    exit();
  }
}

