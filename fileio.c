#include "fileio.h"
#include <string.h>
#include <stdlib.h>//для atoi
int readline(FILE *f, int *buffer, int max_size) {
    char line[100000];
    if (!fgets(line, sizeof(line), f)) return 0;
    int count = 0;
    char *token = strtok(line, " \n\r");  // Разбиваем по пробелам
    while (token != NULL && count < max_size) {
        buffer[count++] = atoi(token);  // Превращаем в число
        token = strtok(NULL, " \n\r");
    }
    return count;
}
int writenumbers(char *filename, int *arr, int size) {
    FILE *file = fopen(filename, "w");
    if (!file) return 0;
    for (int i = 0; i < size; i++) {
        fprintf(file, "%d ", arr[i]);
    }
    fclose(file);
    return 1;
}