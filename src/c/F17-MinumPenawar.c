#include "../header/common.h"

void minumPenawar(User *current_user, ListStatObat list_obat){
  // Jika perut tidak kosong
	if (isEmptyStack(&current_user->perut) != 1){
		for(int i = 0; i < list_obat.nEff; i++){
			if(list_obat.buffer[i].obat_id == current_user->perut.top){
				printf("GULPPP... %s berhasil diminum!!", list_obat.buffer[i].nama_obat);
			}
		}
		enqueue(current_user->inventory.arr, current_user->perut.top);
		pop(&current_user->perut);
	} else {
    // Jika perut kosong
		printf("Perut kosong, belum ada obat yang dimakan.");
	}
}
