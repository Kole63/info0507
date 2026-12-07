all: main.exe

liste.o: liste.c liste.h
	gcc -Wall -Wextra -Werror -c liste.c -o liste.o

alarme.o: alarme.c liste.h
	gcc -Wall -Wextra -Werror -c alarme.c -o alarme.o

main.exe: liste.o alarme.o
	gcc -Wall -Wextra -Werror liste.o alarme.o -o main.exe

run: main.exe
	./main.exe
e: enchere.c
	gcc enchere.c -o e.o
	./e.o
clean:
	rm -f *.o main.exe


