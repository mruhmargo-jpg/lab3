#include "queue.h"
#include <stdlib.h>
void queueinit(Queue *q) {
    q->start = NULL;
    q->end = NULL;
}
int isempty(Queue *q) {
    return q->start == NULL;
}
void queuepush(Queue *q, int value) {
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
int queuepop(Queue *q) {
    if (q->start == NULL) return 0;
    Node *temp = q->start;
    int val = temp->data;
    q->start = temp->next;
    if (q->start == NULL) q->end = NULL;
    free(temp);
    return val;
}
Node* getfirst(Queue *q) {
    return q->start;
}
void queuefree(Queue *q) {
    while (q->start != NULL) queuepop(q);
}