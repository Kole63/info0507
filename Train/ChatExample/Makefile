
CC = gcc
CFLAGS = -Wall -Wextra -Werror -pthread

all: main.exe

file.o: file.c file.h
	$(CC) $(CFLAGS) -c file.c -o file.o

main.o: main.c file.h
	$(CC) $(CFLAGS) -c main.c -o main.o

main.exe: file.o main.o
	$(CC) $(CFLAGS) file.o main.o -o main.exe

run: main.exe
	./main.exe

clean:
	rm -f *.o *.exe
