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

void initqueue(Queue *q){
    q->back = 0;
    q->front= -1;
}
//inisialisasi queue
boolean isEmptyQueue( Queue *q){
    return q->front == q->back -1;
}
// mengembalikan 1 jika queue kosong
boolean isFullQueue(Queue *q){
    return q->back == MAX_SIZE ;
}
// mengembalikan 1 jika queue penuh

void enqueue(Queue* q, int value){
    if (isFull(q))
    {
        printf("Queue Penuh lakukan inisialasi ulang queue (Penambahan data akan di overwrite pada data sebelumnya)\n");
        return;
    }
    q->arr[q->back] = value;
    q->back++;
}
// memasukkan sebuah elemen dari posisi paling belakang
void dequeue(Queue* q){
    if (isEmpty(q))
    {
        printf("Queue Kosong\n");
        return;
    }
    q->front++;
}
// mengeluarkan sebuah elemen dari posisi paling depan
int peekqueue(Queue* q){
    if (isEmpty(q))
    {
        printf("Queue Kosong\n");
        return -1;
    }
    return q->arr[q->front+1];
}
// mengembalikan elemen pada posisi paling depan queue



#endif