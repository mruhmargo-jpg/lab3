#ifndef FILEIO_H
#define FILEIO_H
#include <stdio.h>
#include "queue.h"
int read_line(FILE *f, Queue *q);
int write_queue(char *filename, Queue *q);
#endif