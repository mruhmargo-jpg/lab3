#ifndef LIST_H
#define LIST_H
typedef struct Node {
    int data;
    struct Node *next;
} Node;
typedef struct {
    Node *head;
} List;
void init(List *list);
void insert(List *list, int value);
void delete(List *list, int value);
void edit(List *list, int position, int new_value);
void print(const List *list);
void free(List *list);
#endif