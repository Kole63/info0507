
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include "file.h"
#include <unistd.h>
#define NB_TRAVAILLEURS 3
#define NB_COMMANDES 10

File f;

int nb_commandes_traitees = 0;
pthread_mutex_t mutex_compteur = PTHREAD_MUTEX_INITIALIZER;

/* Fonction déjà fournie */
void traiter_commande(int commande, int id) {
    printf("Commande %d traitée par le travailleur %d\n",
           commande, id);
    sleep(2);
}

/* TODO 1 : fonction du producteur */
void* producteur(void* args) {
    (void)args;
    for(int i = 1; i <= NB_COMMANDES; i++) {
        enfiler(&f,i);
    }

    terminer_file(&f);
    return NULL;
}

/* TODO 2 : fonction des travailleurs */
void* travailleur(void* args) {

    int id = *(int*)args;
    int commande;

    while(1) {

        commande = defiler(&f);

        if(commande == -1) {
            break;
        }

        traiter_commande(commande, id);

        pthread_mutex_lock(&mutex_compteur);

        nb_commandes_traitees++;

        pthread_mutex_unlock(&mutex_compteur);
    }

    return NULL;
}

int main() {

    pthread_t prod;
    pthread_t workers[NB_TRAVAILLEURS];

    int ids[NB_TRAVAILLEURS];

    initialiser_file(&f);

    /* TODO 3 : créer le thread producteur */
    pthread_create(&prod,NULL,&producteur,NULL);

    /* TODO 4 : créer les trois travailleurs */

    for(int i = 0; i < NB_TRAVAILLEURS; i++) {
        ids[i] = i + 1;

        pthread_create(&workers[i],NULL,travailleur, &ids[i]);
    }
    /* TODO 5 : attendre la fin des threads */
    pthread_join(prod, NULL);
    for(int i = 0; i < NB_TRAVAILLEURS; i++) {
        pthread_join(workers[i],NULL);
    }
    printf("Nombre de commandes traitées : %d\n",nb_commandes_traitees);

    detruire_file(&f);

    pthread_mutex_destroy(&mutex_compteur);

    return 0;
}
