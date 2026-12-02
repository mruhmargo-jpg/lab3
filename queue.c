#include "queue.h"
#include <stdio.h>
void queueinit(Queue *q) {
    q->start = 0;
    q->end = -1;
}
void queuepush(Queue *q, int value) {
    if (q->end + 1 >= maxelem) {
        printf("Очередь переполнена!\n");
        return;
    }
    q->end++;
    q->data[q->end] = value;
}
void queueprint(Queue *q) {
    if (q->end == -1) {
        printf("Очередь пуста\n");
        return;
    }
    for (int i = q->start; i <= q->end; i++) {
        printf("%d ", q->data[i]);
    }
    printf("\n");
}