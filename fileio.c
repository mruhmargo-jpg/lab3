#include "fileio.h"
#include <stdlib.h>
int readline(FILE *f, Queue *q) {
    int val, c, found = 0;
    while (1) {
        c = getc(f);//берем 1 символ из файла
        if (c == EOF) {
            if (found == 0) return 0;
            break;
        }
        if (c == '\n') {
            if (found > 0) break;
            continue;
        }
        ungetc(c, f); //символ не пробел и не \n то возвращаем
        if (fscanf(f, "%d", &val) == 1) {//если число то хорошо
            queuepush(q, val);
            found++;
        } else {
            c = getc(f);
            if (c == EOF) break;
        }
    }
    return found;
}
int writequeue(char *filename, Queue *q) {
    FILE *file = fopen(filename, "w");
    if (!file) return 0;
    Node *cur = q->start;
    while (cur != NULL) {
        fprintf(file, "%d ", cur->data);
        cur = cur->next;
    }
    fclose(file);
    return 1;
}