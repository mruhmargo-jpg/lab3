#ifndef QUEUE_H
#define QUEUE_H
#define maxelem 100000
typedef struct {
    int data[maxelem];
    int start;
    int end;
} Queue;
void init(Queue *q);
void push(Queue *q, int value);
void print(Queue *q);
#endif