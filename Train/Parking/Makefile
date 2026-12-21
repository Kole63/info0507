
CC = gcc
CFLAGS = -Wall -Wextra -Werror -pthread

all: main.exe

parking.o: parking.c parking.h
	$(CC) $(CFLAGS) -c parking.c -o parking.o

main.o: main.c parking.h
	$(CC) $(CFLAGS) -c main.c -o main.o

main.exe: parking.o main.o
	$(CC) $(CFLAGS) parking.o main.o -o main.exe

run: main.exe
	./main.exe

clean:
	rm -f *.o *.exe
