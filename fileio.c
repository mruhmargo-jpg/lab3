#include "fileio.h"
#include <stdlib.h>
int read_line(FILE *f, Queue *q) {
    int val, c, found = 0;
    while ((c=getc(f)) != EOF) {//берем 1 символ из файла
        if (c == '\n') break;
        if ((c>='0' && c<='9') || c=='-'){
            ungetc(c,f);//возвращаем символ обратно
            fscanf(f,"%d",val);//читаем все число
            queue_push(q,val);
            found++;
        }
    }
    return found;
}
int write_queue(char *filename, Queue *q) {
    FILE *file = fopen(filename, "w");
    if (!file) return 0;
    Queue temp = {NULL, NULL};
    while (q->start != NULL) {
        int val = queue_pop(q);
        fprintf(file, "%d ", val);
        queue_push(&temp, val);
    }
    while (temp.start != NULL) {
        queue_push(q, queue_pop(&temp));
    }
    fclose(file);
    return 1;
}