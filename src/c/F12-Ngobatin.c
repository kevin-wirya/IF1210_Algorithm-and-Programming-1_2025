#include "common.h"

void Ngobatin(Denah *peta, ListDin* users, ListStatObatPenyakit list_obat, ListStatPenyakit list_penyakit,ListStatObat namaobat, User** currentuser){
    if ((*currentuser) == NULL)
    {
        printf("Login terlebih dahulu!\n");
        return;
    }

    if (strcmp((*currentuser)->role, "dokter") != 0 )
    {
        printf("Pengobatan hanya bisa dilakukan oleh dokter!\n");
        return;
    }
    
    int row = -1,col = -1;
    for (int i = 0; i<peta->rows; ++i){ //Menunjukkan daftar dokter yang tersedia, termasuk yang dalam ruangannya udah penuh
        for (int j = 0; j<peta->cols; ++j){
            if (peta->status_ruangan[i][j] == (*currentuser)->id){
                row = i+1;
                col = j+1;
                break;
            }
        }
        if (row != -1)
        {
            break;
        }
    }
    if (banyakPasienDiRuangan(*peta,row-1,col-1) == 0)
    {
        printf("Ruangan kosong, Tidak ada pasien untuk diobati\n");
        return;
    }
    int idPenyakit;
    int idUsertemp = peta->dalam_ruangan[row-1][col-1].head->value; // ID ASLI
    int idUser; // INDEX PADA BUFFER
    for (int i = 0; i < users->nEff; i++)
    {
        if (users->buffer[i].id == idUsertemp)
        {
            idUser = i;
            break;
        }
        
    }
    
    if (idUsertemp >= peta->capacitystatuspasien)
    {
        resizePeta(peta,peta->maxrow,peta->maxcol,peta->capacitystatuspasien*2);
    }
    if (peta->status_pasien[idUsertemp-1] == 0 && strcmp("",users->buffer[idUser].riwayat_penyakit) == 0)
    {
        printf("Pasien tidak memiliki penyakit dan belum di diagnosis\n");
        return;
    }
    if (peta->status_pasien[idUsertemp-1] == 2)
    {
        printf("Pasien sedang melalui proses pengobatan\n");
        return;
    }
    if (idUsertemp > peta->maxIDpasien)
    {
        peta->maxIDpasien = idUser; // untuk membantu proses realokasi memori, agar tidak menghapus data pasien yang sudah ada
    }
    printf("Dokter sedang mengobati pasien %s!\n",users->buffer[idUser].username);;
    for (int i = 1; i <= list_penyakit.nEff; i++)
    {
        if (strcmp(list_penyakit.buffer[i].nama_penyakit, users->buffer[idUser].riwayat_penyakit ) == 0)
        {
            idPenyakit = i;
            printf("Pasien memiliki penyakit %s\n",list_penyakit.buffer[i].nama_penyakit);
            printf("Obat yang harus diberikan:\n");
            break;
        }
    }
    int counter = 1;
    for (int i = 0; i < list_obat.nEff; i++)
    {
        if (list_obat.buffer[i].penyakit_id == idPenyakit)
        {
            int idObat = list_obat.buffer[i].obat_id;
            Node *node = CreateNewNode(idObat);
            if (idUser >= peta->inv.actualCapacity)
            {
                expandInventory(&peta->inv,idUser);
            }
            InsertHead(peta->inv.arr[idUsertemp-1].head,node);
            printf("%d. %s\n",counter,namaobat.buffer[idObat-1].nama_obat);
            counter++;
        }
    }

    peta->status_pasien[idUsertemp-1] = 2; // status pasien menjadi sedang melalui pengobatan
}

