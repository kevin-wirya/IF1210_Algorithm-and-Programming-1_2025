Queue:
    initqueue(Queue *q)             : inisialisasi queue dengan nilai back 0 dan front -1 
    enqueue(Queue *q, int val)      : penambahan elemen di belakangan queue
    dequeue(Queue *q)               : penghapusan elemen paling depan di queue (Penghapusan tidak benar benar terjadi front hanya dimajukan)
    peekQueue(Queue *q)             : Mengembalikan elemen paling depan di queue
    isFullQueue (Queue *q)          : Mengembalikan 1 jika Queue penuh
    isEmptyQueue (Queue *q)         : Mengembalikan 1 jika Queue kosong
    printQueue(Queue q)             : Melakukan print dari posisi paling depan (front) ke paling belakang (back)
Stack:
    initstack(Stack *stack)         : inisialisasi stack dengan nilai top -1
    push(Stack *stack, int val)     : Penambahan elemen pada posisi paling atas pada stack(stack.top)
    pop(Stack *stack)               : penghapusan dan pengembalian nilai paling atas pada stack(nilai tidak benar benar terhapus(top dikurangi))
    peekstack(Stack *stack)         : Mengembalikan nilai paling atas pada stack
    isFullStack (Stack *stack)      : Mengembalikan 1 jika Stack penuh
    isEmptyStack (Stack *stack)     : Mengembalikan 1 jika Stack kosong
    printStack(Stack s)             : Melakukan print dari posisi paling atas stack ke paling bawah