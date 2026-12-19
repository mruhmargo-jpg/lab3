#include <stdio.h>
#include "sort.h"
void selection_sort(Queue *q) {//сортировка выбором
    Queue result = {NULL, NULL};
    int count = 0;
    while (q->start != NULL) {
        queue_push(&result, queue_pop(q));
        count++;
    }
    while (result.start != NULL) {
        queue_push(q, queue_pop(&result));
    }
    for (int i = 0; i < count; i++) {
        int min = queue_pop(q);
        for (int j = 1; j < count - i; j++) {
            int val = queue_pop(q);
            if (val < min) {
                queue_push(q, min);
                min = val;
            } else {
                queue_push(q, val);
            }
        }
        queue_push(&result, min);
    }
    while (result.start != NULL) {
        queue_push(q, queue_pop(&result));
    }
}
void quick_sort(Queue *q) {//быстрая сортировка
    if (q->start == NULL) return;
    int pivot = queue_pop(q);
    Queue less = {NULL, NULL};
    Queue greater = {NULL, NULL};
    while (q->start != NULL) {
        int val = queue_pop(q);
        if (val < pivot) {
            queue_push(&less, val);
        } else {
            queue_push(&greater, val);
        }
    }
    quick_sort(&less);
    quick_sort(&greater);
    while (less.start != NULL) {
        queue_push(q, queue_pop(&less));
    }
    queue_push(q, pivot);
    while (greater.start != NULL) {
        queue_push(q, queue_pop(&greater));
    }
}