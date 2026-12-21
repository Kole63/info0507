#include "file.h"
#include <stdbool.h>

void initialiser_file(File *f) {
    f->tete = f->queue = 0;
    f->nb_elements = 0;
    pthread_mutex_init(&f->mutex, NULL);

    pthread_cond_init(&f->cond_non_vide, NULL);

    pthread_cond_init(&f->cond_non_pleine, NULL);

    f->terminee = 0;
}

bool file_vide(File f) {
    return f.nb_elements == 0;
}

bool file_pleine(File f) {
    return f.nb_elements == CAPACITE;
}

void enfiler(File *f, int valeur) {
    pthread_mutex_lock(&f->mutex);
    while(file_pleine(*f)) {
        pthread_cond_wait(&f->cond_non_pleine, &f->mutex);
    } 
    f->tab[f->queue] = valeur;
    f->queue = (f->queue + 1) % 5;
    f->nb_elements++;
    pthread_cond_broadcast(&f->cond_non_vide);
    pthread_mutex_unlock(&f->mutex);
}

int defiler(File *f) {
    pthread_mutex_lock(&f->mutex);
    while(file_vide(*f) && !f->terminee) {
        pthread_cond_wait(&f->cond_non_vide, &f->mutex);
    } 
    if (file_vide(*f) && f->terminee) {
        pthread_mutex_unlock(&f->mutex);
        return -1;
    }

    int valeur = f->tab[f->tete];
    f->tete = (f->tete + 1) % 5;
    f->nb_elements--;
    pthread_cond_broadcast(&f->cond_non_pleine);

    pthread_mutex_unlock(&f->mutex);

    return valeur;
}
void detruire_file(File *f) {
    pthread_mutex_destroy(&f->mutex);
    pthread_cond_destroy(&f->cond_non_vide);
    pthread_cond_destroy(&f->cond_non_pleine);
}

void terminer_file(File *f) {
    pthread_mutex_lock(&f->mutex);

    f->terminee = 1;

    pthread_cond_broadcast(&f->cond_non_vide);
    pthread_cond_broadcast(&f->cond_non_pleine);

    pthread_mutex_unlock(&f->mutex);
}