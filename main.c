#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#include <limits.h>
#include "queue.h"
#include "fileio.h"
void printqueue(Queue *q) {
    if (isempty(q)) {
        printf("Очередь пуста\n");
        return;
    }
    Queue temp;
    queueinit(&temp);
    while (!isempty(q)) {
        int val = queuepop(q);
        printf("%d ", val);
        queuepush(&temp, val);
    }
    while (!isempty(&temp)) {
        queuepush(q, queuepop(&temp));
    }
    queuefree(&temp);
    printf("\n");
}
void keyboardinput() {
    Queue q;
    queueinit(&q);
    while (1) {
        printf("Введите числа (буква для завершения):\n");
        long long val;
        int overflow = 0;
        while (scanf("%lld", &val) == 1) {
            if (val < INT_MIN || val > INT_MAX) {
                printf("Переполнение! Введите числа заново:\n");
                overflow = 1;
                queuefree(&q);
                queueinit(&q);
                break;
            } else {
                queuepush(&q, (int)val);
            }
        }
        int c;
        while ((c = getchar()) != '\n' && c != EOF);//очищаем буфер
        if (overflow) continue;
        if (q.start == NULL) { printf("Нет чисел\n"); return; }
        break;
    }
    printf("Очередь: ");
    printqueue(&q);
    writequeue("data.txt", &q);
    printf("Записано в data.txt\n");
    selectionsort(&q);
    printf("Сортировка выполнена\n");
    FILE *f = fopen("data.txt", "a");
    if (f) {
        fprintf(f, "\n");
        Node *cur = q.start;
        while (cur != NULL) { fprintf(f, "%d ", cur->data); cur = cur->next; }
        fclose(f);
    }
    printf("Отсортировано: ");
    printqueue(&q);
    queuefree(&q);
}
void runwithfile(char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) { printf("Нет файла\n"); return; }
    Queue q;
    queueinit(&q);
    readline(f, &q);
    fclose(f);
    printf("Исходный:\n");
    printqueue(&q);
    selectionsort(&q);
    printf("Отсортированный:\n");
    printqueue(&q);
    queuefree(&q);
}
int main(int argc, char *argv[]) {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        runwithfile(argv[2]);
    } else {
        int repeat = 1;
        while (repeat) {
            keyboardinput();
            printf("Повторить? (1/0): ");
            int choice = 0;
            if (scanf("%d", &choice) == 1) repeat = (choice == 1);
            else repeat = 0;
            int c;
            while ((c = getchar()) != '\n' && c != EOF);//очищаем буфер ввода
        }
    }
    return 0;
}