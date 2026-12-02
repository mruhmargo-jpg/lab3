#ifndef QUEUE_H
#define QUEUE_H
#define maxelem 100000
typedef struct {
    int data[maxelem];
    int start;
    int end;
} Queue;
void queueinit(Queue *q);
void queuepush(Queue *q, int value);
void queueprint(Queue *q);
#endif