#ifndef FILEIO_H
#define FILEIO_H
#include <stdio.h>
int readline(FILE *f, int *buffer, int maxsize);
int writenumbers(char *filename, int *arr, int size);
#endif