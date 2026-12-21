
#include <stdio.h>
#include <stdlib.h>
#include "file.h"
#include <pthread.h>

bool file_vide(file f) {
    return f.tete == f.queue;
}

bool file_pleine(file f) {
    return (f.queue + 1) % f.longueur == f.tete;
}

void initialiser_file(file* f, size_t l) {
    f->tab_sommets = malloc(sizeof(int) * (l + 1));

    f->longueur = l + 1;
    f->tete = 0;
    f->queue = 0;

    pthread_mutex_init(&f->mutex, NULL);
    pthread_cond_init(&f->cond_non_vide, NULL);
    pthread_cond_init(&f->cond_non_pleine, NULL);
    f->fermee = 0;

}

void enfiler(file* f, int sommet) {

    pthread_mutex_lock(&f->mutex);

    while (file_pleine(*f)) {
        pthread_cond_wait(&f->cond_non_pleine, &f->mutex);
    }

    f->tab_sommets[f->queue] = sommet;
    f->queue = (f->queue + 1) % f->longueur;

    pthread_cond_signal(&f->cond_non_vide);

    pthread_mutex_unlock(&f->mutex);
}

int defiler(file* f) {

    int sommet;

    pthread_mutex_lock(&f->mutex);

    while (file_vide(*f) && !f->fermee) {
        pthread_cond_wait(&f->cond_non_vide, &f->mutex);
    }

    if (file_vide(*f) && f->fermee) {
        pthread_mutex_unlock(&f->mutex);
        return -1;
    }

    sommet = f->tab_sommets[f->tete];
    f->tete = (f->tete + 1) % f->longueur;

    pthread_cond_signal(&f->cond_non_pleine);

    pthread_mutex_unlock(&f->mutex);

    return sommet;
}

void detruire_file(file* f) {

    free(f->tab_sommets);

    pthread_mutex_destroy(&f->mutex);
    pthread_cond_destroy(&f->cond_non_vide);
    pthread_cond_destroy(&f->cond_non_pleine);
}

void fermer_file(file *f) {
    pthread_mutex_lock(&f->mutex);

    f->fermee = 1;

    pthread_cond_broadcast(&f->cond_non_vide);
    pthread_cond_broadcast(&f->cond_non_pleine);

    pthread_mutex_unlock(&f->mutex);
}