#include "../header/common.h"

void minumPenawar(User *current_user, ListStatObat lso){
  // Jika perut tidak kosong
	if (isEmptyStack(&current_user->perut) != 1){
		for(int i = 0; i < lso.nEff; i++){
			if(lso.buffer[i].obat_id == current_user->perut.top){
				printf("GULPPP... %s berhasil diminum!!", lso.buffer[i].nama_obat);
			}
		}
		enqueue(current_user->inventory.arr, current_user->perut.top);
		pop(&current_user->perut);
	} else {
    // Jika perut kosong
		printf("Perut kosong, belum ada obat yang dimakan.");
	}
}
