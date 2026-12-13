#ifndef QUEUE_H
#define QUEUE_H
typedef struct Node {
    int data;
    struct Node *next;
} Node;
typedef struct {
    Node *start;
    Node *end;
} Queue;
void queueinit(Queue *q);
void queuepush(Queue *q, int value);
int queuepop(Queue *q);
Node* getfirst(Queue *q);
void queuefree(Queue *q);
void selectionsort(Queue *q);
void quicksort(Queue *q);
int isempty(Queue *q);
#endif