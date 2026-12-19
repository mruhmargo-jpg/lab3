#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include "queue.h"
#include "fileio.h"
#include "sort.h"
void bench(int size, char *fname) {
    FILE *f = fopen(fname, "w");
    if (!f) return;
    for (int j = 0; j < size; j++) fprintf(f, "%d ", rand());
    fprintf(f, "\n");
    fclose(f);
    Queue q1 = {NULL, NULL};
    Queue q2 = {NULL, NULL};
    f = fopen(fname, "r");
    read_line(f, &q1);
    fclose(f);
    f = fopen(fname, "r");
    read_line(f, &q2);
    fclose(f);
    clock_t t1 = clock();
    selection_sort(&q1);
    clock_t t2 = clock();
    quick_sort(&q2);
    clock_t t3 = clock();
    double time1 = 1.0 * (t2 - t1) / CLOCKS_PER_SEC;
    double time2 = 1.0 * (t3 - t2) / CLOCKS_PER_SEC;
    printf("%d, %f, %f\n", size, time1, time2);
    while (q1.start != NULL) queue_pop(&q1);
    while (q2.start != NULL) queue_pop(&q2);
}
int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    srand(time(NULL));
    printf("Размер, Selection, Quick\n");
    bench(1000,   "test_1000.txt");
    bench(5000,   "test_5000.txt");
    bench(10000,  "test_10000.txt");
    bench(20000,  "test_20000.txt");
    bench(50000,  "test_50000.txt");
    bench(100000, "test_100000.txt");
    return 0;
}