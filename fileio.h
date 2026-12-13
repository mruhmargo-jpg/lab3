#ifndef FILEIO_H
#define FILEIO_H
#include <stdio.h>
#include "queue.h"
int readline(FILE *f, Queue *q);
int writequeue(char *filename, Queue *q);
#endif