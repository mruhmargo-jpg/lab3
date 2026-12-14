#include "fileio.h"
#include <stdlib.h>
int readline(FILE *f, Queue *q) {
    int val, c, found = 0;
    while ((c=getc(f)) != EOF) {//берем 1 символ из файла
        if (c == '\n') break;
        if ((c>='0' && c<='9') || c=='-'){
            ungetc(c,f);//возвращаем символ обратно
            fscanf(f,"%d",val);//читаем все число
            queuepush(q,val);
            found++;
        }
    }
    return found;
}
int writequeue(char *filename, Queue *q) {
    FILE *file = fopen(filename, "w");
    if (!file) return 0;
    Queue temp;
    queueinit(&temp);
    while (!isempty(q)) {
        int val = queuepop(q);
        fprintf(file, "%d ", val);
        queuepush(&temp, val);
    }
    while (!isempty(&temp)) {
        queuepush(q, queuepop(&temp));
    }
    queuefree(&temp);
    fclose(file);
    return 1;
}