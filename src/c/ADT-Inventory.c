#include "common.h"

void createInventory(Inventory *inv){
    inv->arr = (Queue*) malloc(100 * sizeof(Queue));
    for (int i = 0; i < 100; i++)
    {
        initqueue(&inv->arr[0]);
    }
    
    inv->actualCapacity = 100;
}

void expandInventory(Inventory *inv, int idPasien){
    Queue *fake = (Queue*) realloc(inv->arr, (idPasien*2)* sizeof(Queue));
    if (!fake)
    {
        perror("Gagal Realloc Inventory\n");
        exit(1);
    }
    inv->actualCapacity = idPasien*2;
}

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

void printInventory(Inventory *inv, int idPasien, ListStatObat* list_obat){
    Node *cur = inv->arr->head;
    int counter = 1;
    while (cur !=NULL)
    {
        printf("%d. %s\n",counter,list_obat->buffer[cur->value].nama_obat);
        counter++;
        cur = cur->next;
    }


}

void removeFromInventory(Inventory *inv, int index){ // index mulai dari 0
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
            DeleteNode(cur,cur->next);
            counter++;
            break;
        }
        
        counter++;
    }
    printf("Index tersebut tidak ada\n"); //failure sign
}