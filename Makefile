CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic

.PHONY: all clean

all: lab3.exe

lab3.exe: main.o queue.o sort.o file_io.o
	$(CC) main.o queue.o sort.o file_io.o -o lab3.exe

main.o: main.c queue.h sort.h file_io.h
	$(CC) $(CFLAGS) -c main.c -o main.o

queue.o: queue.c queue.h
	$(CC) $(CFLAGS) -c queue.c -o queue.o

sort.o: sort.c sort.h queue.h
	$(CC) $(CFLAGS) -c sort.c -o sort.o

file_io.o: file_io.c file_io.h queue.h
	$(CC) $(CFLAGS) -c file_io.c -o file_io.o

clean:
	cmd /C "del /Q main.o queue.o sort.o file_io.o lab3.exe"