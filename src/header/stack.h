#ifndef STACK_H
#define STACK_H

#include <stdio.h>
#include "boolean.h"
#define MAX_SIZE 100

typedef struct {
    int arr[MAX_SIZE];  
    int top;        
} Stack;  

void initstack(Stack *stack);

boolean isEmptyStack(Stack *stack);

// mengembalikan 1 apabila stack kosong
boolean isFullStack(Stack *stack);

// Mengembalikan 1 (true) apabila stack penuh
void push(Stack *stack, int val);

//Menambahkan val di posisi paling atas stack
int pop (Stack *stack);

// Menghapus (pop) nilai paling atas dan mengembalikannya
int peekstack(Stack *stack);

// Mengembalikan nilai paling atas pada stack
void printStack(Stack s);

#endif