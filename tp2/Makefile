

all: p

run: compteurs_v2.c
	gcc compteurs_v2.c -o compteurs.o -lncurses
	./compteurs.o

p: sous_pref.c
	gcc sous_pref.c -o sous_pref.o -lncurses
	./sous_pref.o
clean:
	rm -f compteurs.o sous_pref.o

