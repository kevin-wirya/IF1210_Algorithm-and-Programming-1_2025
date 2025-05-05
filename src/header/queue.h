#ifndef QUEUE_H
#define QUEUE_H

#include <stdio.h>
#include "boolean.h"
#define MAX_SIZE 100

typedef struct {
    int arr[MAX_SIZE];  
    int back;
    int front;        
} Queue;  

void initqueue(Queue *q);

//inisialisasi queue
boolean isEmptyQueue( Queue *q);

// mengembalikan 1 jika queue kosong
boolean isFullQueue(Queue *q);

// mengembalikan 1 jika queue penuh
void enqueue(Queue* q, int value);

// memasukkan sebuah elemen dari posisi paling belakang
void dequeue(Queue* q);

// mengeluarkan sebuah elemen dari posisi paling depan
int peekqueue(Queue* q);

// mengembalikan elemen pada posisi paling depan queue
void printQueue(Queue q);

#endif