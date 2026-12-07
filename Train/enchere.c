#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <unistd.h>
#include <errno.h>
#include <time.h>

#define NB_ACHETEURS 4

typedef struct {
    bool en_cours;  // y a-t-il une vente en cours ?
    int prix;       // prix actuel de l'article
    int gagnant;    // dernier acheteur ayant renchéri (-1 si aucun)
} Vente;

// Variable globale initialisée : pas de vente en cours au départ
Vente vente = { false, 0, -1 };

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond_debut = PTHREAD_COND_INITIALIZER;    // une vente démarre
pthread_cond_t cond_enchere = PTHREAD_COND_INITIALIZER;  // quelqu'un a renchéri
pthread_cond_t cond_fin = PTHREAD_COND_INITIALIZER;      // la vente est terminée

void *commissaire(void *arg)
{
    (void)arg;

    while (true) {
        int prix;
        printf("Prix de départ du prochain article : ");
        if (scanf("%d", &prix) != 1)  // lecture HORS mutex (scanf bloque)
            return NULL;

        pthread_mutex_lock(&mutex);
        vente.prix = prix;
        vente.gagnant = -1;
        vente.en_cours = true;
        pthread_cond_broadcast(&cond_debut);  // réveille tous les acheteurs

        while (vente.en_cours)                // attend la fin de la vente
            pthread_cond_wait(&cond_fin, &mutex);

        printf("Vendu à l'acheteur %d pour %d !\n", vente.gagnant, vente.prix);
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

void *acheteur(void *arg)
{
    int id = *(int *)arg;

    pthread_mutex_lock(&mutex);
    while (true) {
        // 1. attendre le démarrage d'une vente
        while (!vente.en_cours)
            pthread_cond_wait(&cond_debut, &mutex);

        // 2. participer à la vente
        while (vente.en_cours) {
            if (vente.gagnant != id && rand() % 2 == 1) {
                // je renchéris
                vente.prix++;
                vente.gagnant = id;
                printf("L'acheteur %d renchérit : %d\n", id, vente.prix);
                pthread_cond_broadcast(&cond_enchere);

                // j'attends qu'un autre renchérisse, ou 3 secondes
                struct timespec ts;
                clock_gettime(CLOCK_REALTIME, &ts);
                ts.tv_sec += 3;
                while (vente.en_cours && vente.gagnant == id) {
                    if (pthread_cond_timedwait(&cond_enchere, &mutex, &ts) == ETIMEDOUT)
                        break;
                }
                // 3 secondes sans surenchère : la vente est terminée
                if (vente.en_cours && vente.gagnant == id) {
                    vente.en_cours = false;
                    pthread_cond_signal(&cond_fin);
                }
            } else {
                // je ne renchéris pas : pause de 2 s SANS garder le mutex
                pthread_mutex_unlock(&mutex);
                sleep(2);
                pthread_mutex_lock(&mutex);
            }
        }
    }
    pthread_mutex_unlock(&mutex);
    return NULL;
}

int main(void)
{
    srand(time(NULL));

    pthread_t th_commissaire;
    pthread_t th_acheteurs[NB_ACHETEURS];
    int ids[NB_ACHETEURS];

    pthread_create(&th_commissaire, NULL, commissaire, NULL);
    for (int i = 0; i < NB_ACHETEURS; i++) {
        ids[i] = i + 1;  // un identifiant propre à chaque thread
        pthread_create(&th_acheteurs[i], NULL, acheteur, &ids[i]);
    }

    pthread_join(th_commissaire, NULL);  // le programme tourne tant que le commissaire tourne
    return EXIT_SUCCESS;
}