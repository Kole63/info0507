
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#include "liste_t.h"
#include "file.h"
#include "cellule.h"

#define NB_SOMMETS 12
#define NB_THREADS 4

#define BLANC 0
#define NOIR 1

Liste liste_adj[NB_SOMMETS];
int couleur[NB_SOMMETS];

file f;

int nb_sommets_traites = 0;

/* Protection des couleurs et du compteur */
pthread_mutex_t mutex_etat = PTHREAD_MUTEX_INITIALIZER;


void traiter_sommet(int sommet, int idT) {
    printf("+++Sommet %d traité par le thread %d.+++\n",sommet, idT);
}


void* routine_parcours(void* args) {

    int id = *(int*)args;
    int u;
    Cellule *v;

    while (1) {

        /* Récupération d'un sommet */
        u = defiler(&f);

        /* -1 signifie que le parcours est terminé */
        if (u == -1) {
            break;
        }

        traiter_sommet(u, id);

        /* Mise à jour du compteur */
        pthread_mutex_lock(&mutex_etat);

        nb_sommets_traites++;

        if (nb_sommets_traites == NB_SOMMETS) {
            pthread_mutex_unlock(&mutex_etat);

            /* Réveiller les threads bloqués */
            fermer_file(&f);
            break;
        }

        pthread_mutex_unlock(&mutex_etat);

        /* Parcours des voisins */
        v = liste_adj[u].tete;

        while (v != NULL) {

            pthread_mutex_lock(&mutex_etat);

            if (couleur[v->id_sommet] == BLANC) {

                couleur[v->id_sommet] = NOIR;

                pthread_mutex_unlock(&mutex_etat);

                enfiler(&f, v->id_sommet);

            } else {
                pthread_mutex_unlock(&mutex_etat);
            }

            v = v->suivant;
        }
    }

    return NULL;
}


int main() {

    int i;

    Cellule *v = NULL;

    /* Initialisation des listes et des couleurs */
    for (i = 0; i < NB_SOMMETS; i++) {

        initialiserListe(&liste_adj[i]);

        couleur[i] = BLANC;
    }

    /* Création du graphe */
    int sommets[][2] = {
        {0, 1}, {0, 2}, {1, 3}, {1, 4},
        {2, 5}, {2, 6}, {3, 7}, {4, 7},
        {5, 8}, {6, 8}, {7, 9}, {8, 9},
        {9, 10}, {10, 11}
    };

    int nb_arcs = sizeof(sommets) / sizeof(sommets[0]);

    for (i = 0; i < nb_arcs; i++) {

        ajouterCellule(&liste_adj[sommets[i][0]],sommets[i][1]);

        ajouterCellule(&liste_adj[sommets[i][1]],sommets[i][0]);
    }

    /* Initialisation de la file */
    initialiser_file(&f, NB_SOMMETS);

    /* Le sommet 0 est déjà traité */
    couleur[0] = NOIR;
    nb_sommets_traites = 1;

    /* Enfiler les voisins du sommet 0 */
    v = liste_adj[0].tete;

    while (v != NULL) {

        if (couleur[v->id_sommet] == BLANC) {

            couleur[v->id_sommet] = NOIR;

            enfiler(&f, v->id_sommet);
        }

        v = v->suivant;
    }

    /* Création des threads */
    pthread_t parcours[NB_THREADS];
    int id[NB_THREADS];

    for (i = 0; i < NB_THREADS; i++) {

        id[i] = i + 1;

        pthread_create(&parcours[i],NULL,routine_parcours,&id[i]);
    }

    /* Attendre la fin des threads */
    for (i = 0; i < NB_THREADS; i++) {

        pthread_join(parcours[i], NULL);
    }

    printf("\nNombre de sommets traités : %d\n",nb_sommets_traites);

    /* Libération des ressources */
    detruire_file(&f);

    pthread_mutex_destroy(&mutex_etat);

    return EXIT_SUCCESS;
}
