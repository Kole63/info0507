#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

unsigned long fib(int n)
{
    if (n <= 1)
        return n;

    return fib(n - 1) + fib(n - 2);
}

/* Donnees transmises a chaque thread */
typedef struct {
    int n;
    unsigned long resultat;
} Donnees;

/* Fonction executee par les deux threads */
void *calculer_fib(void *arg)
{
    Donnees *d = (Donnees *) arg;

    d->resultat = fib(d->n);

    return NULL;
}

int main(int argc, char *argv[])
{
    int n;

    pthread_t thread1, thread2;

    Donnees d1, d2;

    unsigned long resultat;

    struct timespec debut, fin;

    if (argc != 2) {
        printf("Usage : ./fib_thread n\n");
        exit(EXIT_FAILURE);
    }

    n = atoi(argv[1]);

    if (n < 0 || n > 92) {
        printf("n doit etre compris entre 0 et 92\n");
        exit(EXIT_FAILURE);
    }

    clock_gettime(CLOCK_MONOTONIC, &debut);

    /* Initialisation des donnees */
    d1.n = n - 1;
    d2.n = n - 2;

    /* Creation des deux threads */
    if (pthread_create(&thread1, NULL, calculer_fib, &d1) != 0) {
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }

    if (pthread_create(&thread2, NULL, calculer_fib, &d2) != 0) {
        perror("pthread_create");
        pthread_join(thread1, NULL);
        exit(EXIT_FAILURE);
    }

    /* Attente des deux threads */
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    /* Addition des resultats */
    resultat = d1.resultat + d2.resultat;

    clock_gettime(CLOCK_MONOTONIC, &fin);

    double temps = (fin.tv_sec - debut.tv_sec)
                 + (fin.tv_nsec - debut.tv_nsec) / 1e9;

    printf("Valeur de Fibonacci d'indice %d : %lu\n",
           n, resultat);

    printf("Temps : %.6f secondes\n", temps);

    return EXIT_SUCCESS;
}
