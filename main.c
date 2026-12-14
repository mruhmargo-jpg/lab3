#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#include <limits.h>
#include "queue.h"
#include "fileio.h"
#include "sort.h"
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
        printf("Введите числа (Enter для завершения):\n");
        long long val;
        int overflow = 0, count = 0;
        while (scanf("%lld", &val) == 1) {
            if (val < INT_MIN || val > INT_MAX) {
                printf("Переполнение! Введите числа заново:\n");
                overflow = 1;
                queuefree(&q);
                queueinit(&q);
                count = 0;
                break;
            } else {
                queuepush(&q, (int)val);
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
    printqueue(&q);
    printf("Выберите сортировку (1 - прямой выбор, 2 - быстрая):\n");
    int choice = 0;
    scanf("%d", &choice);
    while (getchar() != '\n');
    if (choice == 1) {
        printf("Сортировка прямым выбором:\n");
        selectionsort(&q);
    } else if (choice == 2) {
        printf("Быстрая сортировка:\n");
        quicksort(&q);
    } else {
        printf("Неверный выбор, используем прямой выбор\n");
        selectionsort(&q);
    }
    writequeue("data.txt", &q);
    printf("Записано в data.txt\n");
    FILE *f = fopen("data.txt", "a");
    if (f) {
        fprintf(f, "\n");
        Queue temp;
        queueinit(&temp);
        while (!isempty(&q)) {
            int val = queuepop(&q);
            fprintf(f, "%d ", val);
            queuepush(&temp, val);
        }
        while (!isempty(&temp)) {
            queuepush(&q, queuepop(&temp));
        }
        queuefree(&temp);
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
            printf("Повторить? (1/0): ");//ВЫБОР СДЕЛАТЬ
            int choice = 0;
            if (scanf("%d", &choice) == 1) repeat = (choice == 1);
            else repeat = 0;
            int c;
            while ((c = getchar()) != '\n');//очищаем буфер ввода
        }
    }
    return 0;
}