#include "common.h"

// Mmebentukn Inventory kosong dengan kapasitas 100
void createInventory(Inventory *inv){
    inv->arr = (Queue*) malloc(100 * sizeof(Queue));
    if (inv->arr == NULL)
    {
        printf("FAILURE TO ALLOCATE INV\n");
    }
    
    for (int i = 0; i < 100; i++)
    {
        initQueue(&inv->arr[i]);  // gunakan indeks i
    }
    inv->actualCapacity = 100;
}

// Memperluas Inventory
void expandInventory(Inventory *inv, int idPasien){
    Queue *fake = (Queue*) realloc(inv->arr, (idPasien*2)* sizeof(Queue));
    if (!fake)
    {
        perror("Gagal Realloc Inventory\n");
        exit(1);
    }
    inv->actualCapacity = idPasien*2;
}

// Menghitung banyak elemen pada Inventory
int inventoryLength(Inventory *inv){
    int counter = 0;
    Node *cur = inv->arr->head;
    while (cur !=NULL)
    {
        counter++;
        cur = cur->next;
    }
    return counter;
}

// Hilangkan suatu elemen dari Inventory
void removeFromInventory(Inventory *inv, int index){
    int counter = 0;
    Node *cur = inv->arr->head;
    while (cur != NULL)
    {
        if (counter + 1 == index)
        {
            if (cur->next == NULL)
            {
                break;
            }
            deleteNode(cur,cur->next);
            counter++;
            break;
        }
        
        counter++;
    }
    printf("Index tersebut tidak ada\n");
}

// Melakukan print untuk isi inventory pasien
void printInventory(User* current_user, ListStatObat list_obat) {
    if(strcmp(current_user->role, "pasien") != 0) {
        printf("Hanya pasien yang dapat melihat inventory. Kamu bukan pasien!\n");
        return;
    }
    
    if (current_user->inventory.arr == NULL || current_user->inventory.actualCapacity == 0) {
        printf("Inventory kosong.\n");
        return;
    }
    
    Queue* q = &current_user->inventory.arr[0];  // ambil pointer ke queue
    Node* curr = q->head;

    if (curr == NULL) {
        printf("Inventory kosong.\n");
        return;
    }

    int count = 1;
    printf("Isi inventory kamu:\n");
    while (curr != NULL) {
        int id = curr->value;
        int idx = searchObatByID(list_obat, id);
        if (idx != -1) {
            printf("%d. ID: %d, Nama: %s\n", count, id, list_obat.buffer[idx].nama_obat);
        } else {
            printf("%d. ID: %d, Nama: Tidak ditemukan di daftar obat\n", count, id);
        }
        count++;
        curr = curr->next;
    }
}


// Ambil obat dari queue inventory pasien
int getInventoryPasien(Inventory *inv, int idx) {
    if (inv == NULL || inv->arr == NULL) return -1;

    Queue *q = &inv->arr[0];
    Node *current = q->head;
    int pos = 0;

    while (current != NULL) {
        if (pos == idx) {
            return current->value;
        }
        current = current->next;
        pos++;
    }
    return -1;
}


// Menghapus suatu obat pada Inventory berdasarkan ID
boolean  deleteInventoryByID(Queue* q, int id) {
    Node* curr = q->head;
    Node* prev = NULL;

    while (curr != NULL) {
        if (curr->value == id) {
            if (prev == NULL) {
                q->head = curr->next;
                if (q->head == NULL) q->tail = NULL;
            } else {
                prev->next = curr->next;
                if (curr == q->tail) q->tail = prev;
            }
            free(curr);
            return TRUE;
        }
        prev = curr;
        curr = curr->next;
    }
    return FALSE; // Tidak ditemukan
}


