
#ifndef FILE_H
#define FILE_H

#include <pthread.h>

#define CAPACITE 5

typedef struct {
    int tab[CAPACITE];
    int tete;
    int queue;
    int nb_elements;

    pthread_mutex_t mutex;
    pthread_cond_t cond_non_vide;
    pthread_cond_t cond_non_pleine;

    int terminee;
} File;

void initialiser_file(File *f);
void enfiler(File *f, int valeur);
int defiler(File *f) ;
void detruire_file(File *f);
void terminer_file( File *f);
#endif
