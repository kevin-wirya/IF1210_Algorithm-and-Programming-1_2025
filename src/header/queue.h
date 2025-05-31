#ifndef QUEUE_H
#define QUEUE_H

#define MAX_SIZE 100
#include "common.h"
typedef struct {
    Node* head;
    Node* tail;    
} Queue;  

void initQueue(Queue *q);

//inisialisasi queue
boolean isEmptyQueue( Queue *q);

// mengembalikan 1 jika queue kosong
boolean isFullQueue(Queue *q);

// mengembalikan 1 jika queue penuh
void enqueue(Queue* q, int value);

// menambahkan elemen ke antrian
int lengthQueue(Queue* q);

// Menghitung panjang queue
void dequeue(Queue* q);

// Mengeluarkan elemen posisi paling depan
int dequeue2(Queue* q);

// mengeluarkan sebuah elemen dari posisi paling depan lalu mereturn valuenya
int headQueue(Queue* q);

// mengembalikan elemen pada posisi paling depan queue
void printQueue(Queue q);

// mulai dari angka 1, jika tidak ditemukan -1
int findQueuePosition(Queue q, int value);

void clearQueue(Queue *q);

#endif