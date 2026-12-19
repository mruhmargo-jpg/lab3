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
void queue_push(Queue *q, int value);
int queue_pop(Queue *q);
char* queue_to_string();
#endif