#include "common.h"

void initQueue(Queue *q){
    q->tail = NULL;
    q->head = NULL;
}
//inisialisasi queue
boolean isEmptyQueue( Queue *q){
    return q->head == NULL;
}

// mengembalikan 1 jika queue kosong
boolean isFullQueue(Queue *q){ // gabisa penuh awowkkwkwk
    return FALSE;
}

// mengembalikan 1 jika queue penuh
void enqueue(Queue* q, int value){
    Node *newnode = CreateNewNode(value);
    if (isEmptyQueue(q))
    {
        q->head = newnode;
        q->tail = newnode;
    }else{
        q->tail->next = newnode;
        q->tail = q->tail->next;
    }
    
}
// memasukkan sebuah elemen dari posisi paling belakang
int lengthQueue(Queue* q) {
    int count = 0;
    Node* current = q->head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

void dequeue(Queue* q){
    if (isEmptyQueue(q))
    {
        printf("Queue Kosong\n");
        return;
    }
    if (q->head == q->tail) // elemen cuman ada 1
    {
        free(q->head);
        q->head = q->tail = NULL;
    }else
    {
        Node *temp = q->head;
        q->head = q->head->next;
        free(temp);
    }  
}

int dequeue2(Queue* q) {
    if (q->head == NULL) {
        // Queue kosong
        return -1; // Bisa juga pakai nilai khusus lain yang menandakan kosong
    }

    Node* temp = q->head;
    int val = temp->value;
    q->head = q->head->next;
    if (q->head == NULL) {
        // Jika antrian jadi kosong, reset tail juga
        q->tail = NULL;
    }
    free(temp);
    return val;
}

// mengeluarkan sebuah elemen dari posisi paling depan
int headQueue(Queue* q){
    if (isEmptyQueue(q))
    {
        printf("Queue Kosong\n");
        return -1;
    }
    return q->head->value;
}
// mengembalikan elemen pada posisi paling depan queue
void printQueue(Queue q){
    PrintNode(q.head);
    printf("\n");
}

int findQueuePosition(Queue q, int value){ // mulai dari angka 0, jika tidak ditemukan -1
    return FindIndex(q.head, value);
}

void clearQueue(Queue *q) {
    Node *cur = q->head;
    while (cur != NULL) {
        Node *temp = cur;
        cur = cur->next;
        free(temp);
    }
    q->head = NULL;
    q->tail = NULL; 
}
