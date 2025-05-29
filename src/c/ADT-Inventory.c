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
        initqueue(&inv->arr[i]);  // gunakan indeks i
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
void printInventory(User u) {
    printf("Inventory pasien ID %d:\n", u.id);

    if (u.inventory.arr == NULL || u.inventory.actualCapacity == 0) {
        printf("  Inventory kosong.\n");
        return;
    }

    for (int i = 0; i < u.inventory.actualCapacity; i++) {
        printf("  Obat ke-%d: ", i + 1);

        Queue q = u.inventory.arr[i];
        if (q.head == NULL) {
            printf("Kosong\n");
        } else {
            Node* curr = q.head;
            while (curr != NULL) {
                printf("%d ", curr->value);
                curr = curr->next;
            }
            printf("\n");
        }
    }
}

// Ambil obat dari queue inventory pasien
int getInventoryPasien(Inventory *inv, int idx) {
    if (inv == NULL || inv->arr == NULL) return -1;

    Queue *q = &inv->arr[0];  // ambil queue pasien (asumsi index 0)

    Node *current = q->head;
    int pos = 0;

    while (current != NULL) {
        if (pos == idx) {
            return current->value;
        }
        current = current->next;
        pos++;
    }

    // idx di luar panjang queue
    return -1;
}

