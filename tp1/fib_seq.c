#include <stdlib.h>
#include <stdio.h>
#include <time.h>

unsigned long fib(int n) {
	unsigned long x, y;
	
	if (n <= 1)
		return n;
	else {
		x = fib(n - 1);
		y = fib(n - 2);
		return x + y;
	}
}

int main(int argc, char *argv[]) {
	unsigned long f;
	int n, diff_temps;
	time_t temps_1, temps_2;

	if (argc != 2) {
		printf("Usage : ./fib_seq n\n");
		printf("n : no du terme de la suite de fibonacci a calculer\n");
		exit(EXIT_SUCCESS);
	}
	n = atoi(argv[1]);	
	temps_1 = time(NULL);
	f = fib(n);
	temps_2 = time(NULL);
	diff_temps = (int) temps_2 - (int) temps_1;
	printf("Valeur du nombre d'indice %d de la suite de Fibonacci : %lu\n", n, f);
	printf("Temps : %d secondes\n", diff_temps);
	
	return EXIT_SUCCESS;
}