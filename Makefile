CC = gcc
CFLAGS = -Wall -Wextra -std=c11

all: lab3

lab3: main.o list.o queue.o sort.o fileio.o
	gcc $(CFLAGS) -o lab3 main.o list.o queue.o sort.o fileio.o

main.o: main.c
	gcc $(CFLAGS) -c main.c -o main.o

list.o: list.c
	gcc $(CFLAGS) -c list.c -o list.o

queue.o: queue.c
	gcc $(CFLAGS) -c queue.c -o queue.o

sort.o: sort.c
	gcc $(CFLAGS) -c sort.c -o sort.o

fileio.o: fileio.c
	gcc $(CFLAGS) -c fileio.c -o fileio.o

benchmark: benchmark.o list.o sort.o fileio.o
	gcc $(CFLAGS) -o benchmark benchmark.o list.o sort.o fileio.o

benchmark.o: benchmark.c
	gcc $(CFLAGS) -c benchmark.c -o benchmark.o

clean:
	del *.o lab3.exe benchmark.exe

.PHONY: all clean benchmark