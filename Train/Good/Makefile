all: g.o

# # liste.o: liste.c liste.h
# # 	gcc -Wall -Wextra -Werror -c liste.c -o liste.o

# alarme.o: alarme.c liste.h
# 	gcc -Wall -Wextra -Werror -c alarme.c -o alarme.o

# main.exe: liste.o alarme.o
# 	gcc -Wall -Wextra -Werror liste.o alarme.o -o main.exe

# # run: main.exe
# # 	./main.exe
# e: enchere.c
# 	gcc enchere.c -o e.o
# 	./e.o
file.o: file.c file.h
	gcc -Wall -Wextra -Werror -c file.c -o file.o
liste.o: liste_t.c liste_t.h cellule.h
	gcc -Wall -Wextra -Werror -c liste_t.c -o liste.o
main.o: main.c liste_t.h cellule.h file.h
	gcc -Wall -Wextra -Werror -c main.c -o main.o
g.o: main.o liste.o file.o
	gcc -Wall -Wextra -Werror main.o liste.o file.o -o g.o
run: g.o
	./g.o
clean:
	rm -f *.o main.exe


