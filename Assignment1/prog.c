#include <stdio.h>
#include <string.h>
#define SIZE 50

struct CircularBuffer {
    char buffer[SIZE];
    int head;
    int tail;
    int count;
};

void init(struct CircularBuffer *cb) {
    cb->head = 0;
    cb->tail = 0;
    cb->count = 0;
}
// check if buffer is full
int isFull(struct CircularBuffer *cb) {
    return cb->count == SIZE;
}
// check if buffer is empty
int isEmpty(struct CircularBuffer *cb) {
    return cb->count == 0;
}
// write a char to the buffer
void write_cb(struct CircularBuffer *cb, char data) {
    if (isFull(cb)) {
        printf("Buffer Overflow\n");
        return;
    }
    cb->buffer[cb->tail] = data;
    cb->tail = (cb->tail + 1) % SIZE;
    cb->count++;
}
// read a char from the buffer
char read_cb(struct CircularBuffer *cb) {
    if (isEmpty(cb)) {
        printf("Buffer Underflow\n");
        return '\0';
    }
    char data = cb->buffer[cb->head];
    cb->head = (cb->head + 1) % SIZE;
    cb->count--;
    return data;
}
int main() {
    struct CircularBuffer cb;
    init(&cb);
    char name[100];
    char full[200];
 
    printf("Enter your name: ");
    scanf("%s", name);
   
    strcpy(full, name);
    strcat(full, "CE-ESY");

    int len = strlen(full);
    for (int i = 0; i < len; i++) {
        write_cb(&cb, full[i]);
    }
    // read and print the result
    printf("Output: ");
    while (!isEmpty(&cb)) {
        printf("%c", read_cb(&cb));
    }
    printf("\n");
    // make sure buffer is empty
    if (isEmpty(&cb))
        printf("Buffer is empty now\n");
    return 0;
}
