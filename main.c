#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#include "list.h"
#include "queue.h"
#include "sort.h"
#include "fileio.h"
void run_interactive() {
    List list;
    list_init(&list);
    printf("Введите числа (буква для завершения):\n");
    int val;
    while (scanf("%d", &val) == 1) list_insert(&list, val);
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    if (list.head == NULL) { printf("Нет чисел\n"); return; }
    Queue *q = (Queue*)malloc(sizeof(Queue));
    queue_init(q);
    Node *cur = list.head;
    while (cur != NULL) { queue_push(q, cur->data); cur = cur->next; }
    printf("Очередь: ");
    queue_print(q);
    printf("Список: ");
    list_print(&list);
    write_list_to_file("data.txt", &list);
    printf("Записано в data.txt\n");
    clock_t start = clock();
    selection_sort_list(&list);
    clock_t end = clock();
    printf("Сортировка: %f сек\n", (double)(end - start) / CLOCKS_PER_SEC);
    FILE *f = fopen("data.txt", "a");
    if (f) {
        fprintf(f, "\n");
        Node *cur2 = list.head;
        while (cur2 != NULL) { fprintf(f, "%d ", cur2->data); cur2 = cur2->next; }
        fclose(f);
    }
    printf("Отсортировано: ");
    list_print(&list);
    free(q);
    list_free(&list);
}
void run_with_file(char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) { printf("Нет файла\n"); return; }
    List l1, l2;
    list_init(&l1);
    list_init(&l2);
    read_line_into_list(f, &l1);
    read_line_into_list(f, &l2);
    fclose(f);
    printf("Исходный:\n");
    list_print(&l1);
    printf("Отсортированный:\n");
    list_print(&l2);
    list_free(&l1);
    list_free(&l2);
}
int main(int argc, char *argv[]) {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        run_with_file(argv[2]);
    } else {
        int repeat = 1;
        while (repeat) {
            run_interactive();
            printf("Повторить? (1/0): ");
            int choice = 0;
            if (scanf("%d", &choice) == 1) repeat = (choice == 1);
            else repeat = 0;
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
        }
    }
    return 0;
}