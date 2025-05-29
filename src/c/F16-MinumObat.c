#include "../header/common.h"

void minumObat(User *cur_user, ListStatObat list_obat){
	while (cur_user->inventory.actualCapacity > 0) {
		printf("========== DAFTAR OBAT ==========\n");
		printInventory(*cur_user);

		// Mengambil input nomor obat untuk diminum
		int choice;
		printf("\n\n>>> Pilih obat untuk diminum: ");
		scanf("%d", &choice);

		// Looping jika input nomor obat salah
		while (choice > cur_user->inventory.actualCapacity || choice <= 0){
			printf("\n\nPilihan nomor tidak tersedia!\n\n");
			printf("Pilih obat untuk diminum: ");
			scanf("%d", &choice);
		}	

		// Mencari dan mengambil id obat dari inventory
		for (int i = 0; i < choice - 1; i++) {
			Node temp = *cur_user->inventory.arr->head;
			dequeue(cur_user->inventory.arr);
			enqueue(cur_user->inventory.arr, temp.value);
		}
		int cur_id = cur_user->inventory.arr->head->value;
		dequeue(cur_user->inventory.arr);

		// Mencari nama obat untuk diprint
		push(&cur_user->perut, cur_id);
		for(int i = 0; i < lso.nEff; i++){
			if(list_obat.buffer[i].obat_id == cur_id){
				printf("GULPPP... %s berhasil diminum!!", list_obat.buffer[i].nama_obat);
			}
		}
	} 

	// Jika tidak ada obat yang perlu diminum lagi
	printf("========== DAFTAR OBAT ==========\n");
	printf("- Tidak ada -");
}
