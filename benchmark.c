#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "list.h"
#include "sort.h"
#include "fileio.h"
int main() {
    srand(time(NULL));
    int sizes[] = {1000, 5000, 10000, 20000, 50000, 100000};
    printf("Размер, Selection, Quick\n");
    for (int i = 0; i < 6; i++) {
        int size = sizes[i];
        char fname[50];
        sprintf(fname, "test_%d.txt", size);
        FILE *f = fopen(fname, "w");
        for (int j = 0; j < size; j++) fprintf(f, "%d ", rand());
        fprintf(f, "\n");
        fclose(f);
        List l1, l2;
        list_init(&l1);
        list_init(&l2);
        f = fopen(fname, "r");
        read_line_into_list(f, &l1);
        fclose(f);
        f = fopen(fname, "r");
        read_line_into_list(f, &l2);
        fclose(f);
        clock_t t1 = clock();
        selection_sort_list(&l1);
        clock_t t2 = clock();
        quick_sort_list(&l2);
        clock_t t3 = clock();
        printf("%d, %f, %f\n", size,
            (double)(t2-t1)/CLOCKS_PER_SEC,
            (double)(t3-t2)/CLOCKS_PER_SEC);
        list_free(&l1);
        list_free(&l2);
    }
    return 0;
}