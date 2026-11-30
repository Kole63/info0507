all: main.exe

# compile: exercice1.c
# 	gcc exercice1.c -o main -lgsl
# run:
# 	./main 100 10
# ex2: exercice2.c
# 	gcc exercice2.c -o main -lgsl -pthread
# 	./main
# ncurses :
# 	gcc ncurses.c -o main -lgsl -lncurses -pthread
# 	./main $(ARGS)

# f :
# 	gcc fourmis.c -o main -lgsl -lncurses -pthread
# 	./main
# f1 :
# 	gcc fourmis_v1.c -o main -lgsl -lncurses -pthread
# 	./main
# f2.o: fourmis_v2.c coord.h
# 	gcc fourmis_v2.c coord.h  -lgsl -lncurses -pthread
# 	./a.out
# f2.o: fourmis_v2.c coord.h
# 	gcc -Wall -Wextra -Werror -c fourmis_v2.c 
# a.exe: f2.o
# 	gcc -Wall -Wextra -Werror f2.o -o a.exe
file.o: file.c file.h requete.h
	gcc -Wall -Wextra -Werror -c file.c
fourmis_v2.o: fourmis_v2.c file.h coord.h requete.h
	gcc -Wall -Wextra -Werror -c fourmis_v2.c  -lgsl -lncurses -pthread
main.exe: file.o fourmis_v2.o
	gcc -Wall -Wextra -Werror file.o fourmis_v2.o  -lgsl -lncurses -pthread -o main.exe 
run: 
	./main.exe
clean:
	rm -f main *.o *.exe