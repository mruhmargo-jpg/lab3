#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define maxxsize 200000
void generatetest(char *filename, int size) {
    FILE *f = fopen(filename, "w");
    if (!f) return;
    for (int i = 0; i < size; i++) {
        fprintf(f, "%d ", rand());
    }
    fprintf(f, "\n");
    fclose(f);
}
int main() {
    int *arr1 = (int*)malloc(maxxsize * sizeof(int));
    int *arr2 = (int*)malloc(maxxsize * sizeof(int));
    if (!arr1 || !arr2) {
        printf("Ошибка выделения памяти\n");
        return 1;
    }
    int sizes[] = {1000, 5000, 10000, 20000, 50000, 100000};
    int numsizes = sizeof(sizes) / sizeof(sizes[0]);
    printf("Размер, Selection_Sort_сек, Quick_Sort_сек\n");
    for (int i = 0; i < numsizes; i++) {
        int size = sizes[i];
        char filename[50];
        sprintf(filename, "test_%d.txt", size);
        generatetest(filename, size);
        FILE *f = fopen(filename, "r");
        int read_size1 = readline(f, arr1, maxxsize);
        fclose(f);
        f = fopen(filename, "r");
        int read_size2 = readline(f, arr2, maxxsize);
        fclose(f);
        clock_t start = clock();
        selection_sort(arr1, read_size1);
        clock_t end = clock();
        double time_selection = (double)(end - start) / CLOCKS_PER_SEC;
        start = clock();
        quick_sort_wrapper(arr2, read_size2);
        end = clock();
        double time_quick = (double)(end - start) / CLOCKS_PER_SEC;
        printf("%d, %f, %f\n", size, time_selection, time_quick);
    }
    free(arr1);
    free(arr2);
    return 0;
}