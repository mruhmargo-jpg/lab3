#ifndef FILEIO_H
#define FILEIO_H
#include <stdio.h>
#include "list.h"
int readline(FILE *f, List *list);
int writelist(char *filename, List *list);
#endif