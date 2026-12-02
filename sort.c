#include "sort.h"
#include <stdlib.h>
void selectionsort(List *list) {
    if (list->head == NULL) return;
    Node *sorted = NULL;
    while (list->head != NULL) {
        Node *min_prev = NULL;
        Node *min = list->head;
        Node *prev = NULL;
        Node *cur = list->head;
        while (cur != NULL) {
            if (cur->data < min->data) { min = cur; min_prev = prev; }
            prev = cur;
            cur = cur->next;
        }
        if (min_prev == NULL) list->head = min->next;
        else min_prev->next = min->next;
        min->next = sorted;
        sorted = min;
    }
    list->head = sorted;
}
Node* partition(Node *head, Node **left, Node **right) {
    int pivot = head->data;
    Node *less = NULL, *greater = NULL;
    Node *cur = head->next;
    head->next = NULL;
    while (cur != NULL) {
        Node *next = cur->next;
        if (cur->data < pivot) {
            cur->next = less;
            less = cur;
        } else {
            cur->next = greater;
            greater = cur;
        }
        cur = next;
    }
    *left = less;
    *right = greater;
    return head;
}
Node* quicksort1(Node *head) {
    if (head == NULL || head->next == NULL) return head;
    Node *left, *right;
    Node *pivot = partition(head, &left, &right);
    left = quicksort1(left);
    right = quicksort1(right);
    pivot->next = right;
    if (left == NULL) return pivot;
    Node *cur = left;
    while (cur->next != NULL) cur = cur->next;
    cur->next = pivot;
    return left;
}
void quicksort(List *list) {
    list->head = quicksort1(list->head);
}