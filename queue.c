#include "queue.h"
#include <stdlib.h>
void queue_push(Queue *q, int value) {
    Node *n = (Node*)malloc(sizeof(Node));
    n->data = value;
    n->next = NULL;
    if (q->end == NULL) {
        q->start = n;
        q->end = n;
    } else {
        q->end->next = n;
        q->end = n;
    }
}
int queue_pop(Queue *q) {
    if (q->start == NULL) return 0;
    Node *temp = q->start;
    int val = temp->data;
    q->start = temp->next;
    if (q->start == NULL) q->end = NULL;
    free(temp);
    return val;
}