#include "list.h"
#include <stdio.h>
#include <stdlib.h>

void init(List *list) {
    list->head = NULL;
}
void insert(List *list, int value) {
    Node *n = (Node*)malloc(sizeof(Node));
    n->data = value;
    n->next = NULL;
    if (list->head == NULL) {
        list->head = n;
    } else {
        Node *cur = list->head;
        while (cur->next != NULL) cur = cur->next;
        cur->next = n;
    }
}
void delete(List *list, int value) {
    Node *prev = NULL;
    Node *cur = list->head;
    while (cur != NULL) {
        if (cur->data == value) {
            if (prev == NULL) list->head = cur->next;
            else prev->next = cur->next;
            free(cur);
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}
void edit(List *list, int position, int newvalue) {
    Node *cur = list->head;
    for (int i = 0; i < position && cur != NULL; i++) cur = cur->next;
    if (cur != NULL) cur->data = newvalue;
}
void print(List *list) {
    Node *cur = list->head;
    while (cur != NULL) {
        printf("%d ", cur->data);
        cur = cur->next;
    }
    printf("\n");
}
void free(List *list) {
    Node *cur = list->head;
    while (cur != NULL) {
        Node *temp = cur;
        cur = cur->next;
        free(temp);
    }
    list->head = NULL;
}