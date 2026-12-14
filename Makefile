lab3.exe: main.o queue.o fileio.o sort.o
	gcc main.o queue.o fileio.o sort.o -o lab3.exe

queue.o: queue.c queue.h
	gcc -c queue.c

fileio.o: fileio.c fileio.h queue.h
	gcc -c fileio.c

sort.o: sort.c sort.h queue.h
	gcc -c sort.c

main.o: main.c queue.h fileio.h sort.h
	gcc -c main.c

benchmark.exe: benchmark.o queue.o fileio.o sort.o
	gcc benchmark.o queue.o fileio.o sort.o -o benchmark.exe

benchmark.o: benchmark.c queue.h fileio.h sort.h
	gcc -c benchmark.c

.PHONY: all clean

clean:
	del *.o lab3.exe benchmark.exe

all: lab3.exe