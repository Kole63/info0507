#include "liste.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <pthread.h>
#include <unistd.h>
#include <errno.h>

Liste liste;

int cond_add = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;
int reveiller = 0;
bool expired = false;
void *sonnerAlarmesThread(void *arg)
{
    (void)arg;
    pthread_mutex_lock(&mutex);

    while (1)
    {
        while (liste.tete == NULL)
            pthread_cond_wait(&cond, &mutex);

        Cellule *premiere = liste.tete;
        struct timespec ts = { .tv_sec = premiere->echeance, .tv_nsec = 0 };

        int ret = pthread_cond_timedwait(&cond, &mutex, &ts);

        if (ret == ETIMEDOUT && liste.tete != NULL
            && liste.tete->echeance <= time(NULL))
        {
            sonnerAlarmes(&liste, liste.tete);
        }
        /* sinon : réveil par signal -> on reboucle et on relit la tête */
    } 

    pthread_mutex_unlock(&mutex);
    return NULL;
}

int main() {
    
    initialiserListe(&liste);

    int stop = 0;
    pthread_t thread;
    pthread_create(&thread, NULL, sonnerAlarmesThread, NULL);

    do {
        int alarme, echeance;
        printf("Entrez l'alarme (0 pour arrêter): ");
        scanf("%d", &alarme);
        if (alarme == 0) {
            stop = 1;
            break;
        }
        echeance = alarme + time(NULL);
        
        Cellule *cellule = (Cellule *)malloc(sizeof(Cellule));
        initialiserCellule(cellule, alarme, echeance);
        pthread_mutex_lock(&mutex);
        ajouterCellule(&liste, cellule);
        pthread_cond_signal(&cond);
        pthread_mutex_unlock(&mutex);


    } while (!stop);
}
