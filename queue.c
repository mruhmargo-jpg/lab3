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
void selectionsort(Queue *q) {//сортировка выбором
    Queue result;
    queueinit(&result);
    int count = 0;
    Queue temp;
    queueinit(&temp);
    while (!isempty(q)) {
        int val = queuepop(q);
        queuepush(&temp, val);
        count++;
    }
    while (!isempty(&temp)) {
        queuepush(q, queuepop(&temp));
    }
    queuefree(&temp);
    for (int i = 0; i < count; i++) {
        int min = queuepop(q);
        for (int j = 1; j < count - i; j++) {
            int val = queuepop(q);
            if (val < min) {
                queuepush(q, min);
                min = val;
            } else {
                queuepush(q, val);
            }
        }
        queuepush(&result, min);
    }
    while (!isempty(&result)) {
        queuepush(q, queuepop(&result));
    }
    queuefree(&result);
}
void quicksort(Queue *q) {//быстрая сортировка
    if (isempty(q)) return;
    int pivot = queuepop(q);
    Queue less, greater;
    queueinit(&less);
    queueinit(&greater);
    while (!isempty(q)) {
        int val = queuepop(q);
        if (val < pivot) {
            queuepush(&less, val);
        } else {
            queuepush(&greater, val);
        }
    }
    quicksort(&less);
    quicksort(&greater);
    while (!isempty(&less)) {
        queuepush(q, queuepop(&less));
    }
    queuepush(q, pivot);
    while (!isempty(&greater)) {
        queuepush(q, queuepop(&greater));
    }
    
    queuefree(&less);
    queuefree(&greater);
}