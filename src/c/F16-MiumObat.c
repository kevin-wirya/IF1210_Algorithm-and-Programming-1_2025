#include "common.h"

void minumObat(ListDin *users, ListStatObat* list_obat){
  
  printf(" ====== DAFTAR OBAT ======\n");

	
  printf(">> Pilih obat untuk diminum: \n");
  int pilihan; 
  scanf("%d", &pilihan);
	while(!(1 <= pilihan && pilihan <= 5)){
		printf("\nPilihan nomor tidak tersedia!\n");
		printf(">> Pilih obat untuk diminum: \n");
		scanf("%d", &pilihan);
	}
}


