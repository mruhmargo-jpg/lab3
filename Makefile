CC = gcc
CFLAGS = -Wall -Wextra -std=c11

all: lab3

lab3: main.o queue.o fileio.o
	gcc $(CFLAGS) -o lab3 main.o queue.o fileio.o

main.o: main.c
	gcc $(CFLAGS) -c main.c -o main.o

queue.o: queue.c
	gcc $(CFLAGS) -c queue.c -o queue.o

fileio.o: fileio.c
	gcc $(CFLAGS) -c fileio.c -o fileio.o

benchmark: benchmark.o queue.o fileio.o
	gcc $(CFLAGS) -o benchmark benchmark.o queue.o fileio.o

benchmark.o: benchmark.c
	gcc $(CFLAGS) -c benchmark.c -o benchmark.o

run: lab3
	.\lab3.exe

runbench: benchmark
	.\benchmark.exe

clean:
	del *.o lab3.exe benchmark.exe

.PHONY: all clean run runbench