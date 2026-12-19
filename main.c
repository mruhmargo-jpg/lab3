#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#include <limits.h>
#include "queue.h"
#include "fileio.h"
#include "sort.h"
void print_queue(Queue *q) {
    if (q->start == NULL) {
        printf("Очередь пуста\n");
        return;
    }
    Queue temp = {NULL, NULL};
    while (q->start != NULL) {
        int val = queue_pop(q);
        printf("%d ", val);
        queue_push(&temp, val);
    }
    while (temp.start != NULL) {
        queue_push(q, queue_pop(&temp));
    }
    printf("\n");
}
void keyboard_input() {
    Queue q = {NULL, NULL};
    while (1) {
        printf("Введите числа (Enter для завершения):\n");
        long long val;
        int overflow = 0, count = 0;
        while (scanf("%lld", &val) == 1) {
            if (val < INT_MIN || val > INT_MAX) {
                printf("Переполнение! Введите числа заново:\n");
                overflow = 1;
                while (q.start != NULL) queue_pop(&q);
                count = 0;
                break;
            } else {
                int ival = val;
                queue_push(&q, ival);
                count++;
            }
            int c = getchar();
            if (c == '\n') break;
            ungetc(c, stdin);
        }
        if (overflow) continue;
        if (count == 0) { printf("Нет чисел\n"); return; }
        break;
    }
    printf("Очередь: ");
    print_queue(&q);
    printf("Выберите сортировку (1 - прямой выбор, 2 - быстрая):\n");
    int choice = 0;
    scanf("%d", &choice);
    while (getchar() != '\n');
    if (choice == 1) {
        printf("Сортировка прямым выбором:\n");
        selection_sort(&q);
    } else if (choice == 2) {
        printf("Быстрая сортировка:\n");
        quick_sort(&q);
    } else {
        printf("Неверный выбор, используем прямой выбор\n");
        selection_sort(&q);
    }
    write_queue("data.txt", &q);
    printf("Записано в data.txt\n");
    FILE *f = fopen("data.txt", "a");
    if (f) {
        fprintf(f, "\n");
        Queue temp = {NULL, NULL};
        while (q.start != NULL) {
            int val = queue_pop(&q);
            fprintf(f, "%d ", val);
            queue_push(&temp, val);
        }
        while (temp.start != NULL) {
            queue_push(&q, queue_pop(&temp));
        }
        fclose(f);
    }
    printf("Отсортировано: ");
    print_queue(&q);
    while (q.start != NULL) queue_pop(&q);
}
void run_with_file(char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) { printf("Нет файла\n"); return; }
    Queue q = {NULL, NULL};
    read_line(f, &q);
    fclose(f);
    printf("Исходный:\n");
    print_queue(&q);
    printf("Выберите сортировку (1 - прямой выбор, 2 - быстрая):\n");
    int choice = 0;
    scanf("%d", &choice);
    while (getchar() != '\n');
    if (choice == 1) {
        printf("Сортировка прямым выбором:\n");
        selection_sort(&q);
    } else if (choice == 2) {
        printf("Быстрая сортировка:\n");
        quick_sort(&q);
    } else {
        printf("Неверный выбор, используем прямой выбор\n");
        selection_sort(&q);
    }
    printf("Отсортированный:\n");
    print_queue(&q);
    while (q.start != NULL) queue_pop(&q);
}
int main(int argc, char *argv[]) {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        run_with_file(argv[2]);
    } else {
        int repeat = 1;
        while (repeat) {
            keyboard_input();
            printf("Повторить? (1/0): ");
            int choice = 0;
            if (scanf("%d", &choice) == 1) repeat = (choice == 1);
            else repeat = 0;
            int c;
            while ((c = getchar()) != '\n');
        }
    }
    return 0;
}