#include "header/stack.h"

void initstack(Stack *stack){
    stack->top = -1;
}

boolean isEmpty(Stack *stack){
    return stack->top == -1;
}
// mengembalikan 1 apabila stack kosong
boolean isFull(Stack *stack){
    return stack->top == MAX_SIZE -1;
}
// Mengembalikan 1 (true) apabila stack penuh
void push(Stack *stack, int val){
    if (isFull(stack))
    {
        printf("Stack penuh\n");
        return;
    }
    stack->arr[++stack->top] = val;
    printf("Penambahan elemen pada stack berhasil\n");
}
//Menambahkan val di posisi paling atas stack
int pop (Stack *stack){
    if (isEmpty(stack))
    {
        printf("Stack Kosong\n");
        return -1;
    }
    int pop = stack->arr[stack->top];
    stack->top--;
    printf("Mengeluarkan %d dari stack pada posisi ke %d\n", pop, stack->top);
    return pop;
}
// Menghapus (pop) nilai paling atas dan mengembalikannya
int peekstack(Stack *stack){
    if (isEmpty(stack))
    {
        printf("Stack Kosong\n");
        return -1;
    }
    
    return stack->arr[stack->top];
}
// Mengembalikan nilai paling atas pada stack