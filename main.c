#include <stdio.h>
#include <windows.h>
#include "fileio.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "queue.h"
#include "sort.h"
void runinteractive(int *buffer1, int *copy_buf) {
    printf("Введите последовательность чисел через пробел (завершите ввод буквой или Enter):\n");
    int size = 0;
    char token[256];
    while (scanf("%255s", token) == 1) {
        char *endptr;
        long val = strtol(token, &endptr, 10);//превращаем в число
        if (endptr != token) {
            if (size < maxelem) {
                buffer1[size++] = (int)val;
            } else {
                printf("Достигнут максимальный размер массива.\n");
                break;
            }
        } else {
            break;
        }
    }
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    if (size == 0) {
        printf("Числа не введены.\n");
        return;
    }
    Queue *q = (Queue*)malloc(sizeof(Queue));
    init(q);
    for (int i = 0; i < size; i++) {
        push(q, buffer1[i]);
    }
    printf("Очередь создана. Элементы: ");
    print(q);
    char *filename = "data.txt";
    writenumbers(filename, buffer1, size);
    printf("Исходный ряд записан в файл %s\n", filename);
    for (int i = 0; i < size; i++) {
        copy_buf[i] = buffer1[i];
    }
    clock_t start = clock();
    selectionsort(copy_buf, size);
    clock_t end = clock();
    printf("Сортировка прямым выбором выполнена за %f сек\n", (double)(end - start) / CLOCKS_PER_SEC);
    FILE *f = fopen(filename, "a");
    if (f) {
        fprintf(f, "\n");
        for(int i = 0; i < size; i++) fprintf(f, "%d ", copy_buf[i]);
        fclose(f);
    }
    printf("Отсортированный ряд дописан в файл %s\n", filename);
    printf("Отсортированный ряд: ");
    for (int i = 0; i < size; i++) printf("%d ", copy_buf[i]);
    printf("\n");
    free(q);
}
void runwithfile(const char *filename, int *buffer1, int *buffer2) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        printf("Не удалось открыть файл %s\n", filename);
        return;
    }
    int size1 = readline(f, buffer1, maxelem);
    int size2 = readline(f, buffer2, maxelem);
    fclose(f);   
    printf("Предыдущий введенный ряд из файла %s:\n", filename);
    for (int i = 0; i < size1; i++) printf("%d ", buffer1[i]);
    printf("\n");
    if (size2 > 0) {
        printf("Отсортированный ряд из файла %s:\n", filename);
        for (int i = 0; i < size2; i++) printf("%d ", buffer2[i]);
        printf("\n");
    }
}
int main(int argc, char *argv[]) {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    int *buffer1 = (int*)malloc(maxelem * sizeof(int));
    int *buffer2 = (int*)malloc(maxelem * sizeof(int));
    int *copy_buf = (int*)malloc(maxelem * sizeof(int));
    if (!buffer1 || !buffer2 || !copy_buf) {
        printf("Ошибка выделения памяти\n");
        return 1;
    }
    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        runwithfile(argv[2], buffer1, buffer2);
    } else {
        int repeat = 1;
        while (repeat) {
            runinteractive(buffer1, copy_buf);
            printf("Повторить работу? (1 - да, 0 - нет): ");
            int choice = 0;
            if (scanf("%d", &choice) == 1) {
                repeat = (choice == 1);
            } else {
                repeat = 0;
            }
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
        }
    }
    free(buffer1);
    free(buffer2);
    free(copy_buf);
    return 0;
}