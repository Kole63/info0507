#include <stdio.h>
#include <stdlib.h>
#include "file.h"
#include "requete.h"


bool file_vide(file f) {
    return f.tete == f.queue;
}
bool file_pleine(file f) {
    return (f.queue + 1) % f.longueur == f.tete;
}
void initialiser_file(file* f, size_t l) {
    f->req = malloc(sizeof(requete) * l);
    f->longueur = l;
    f->tete = 0;
    f->queue = 0;
    f->mutex = (pthread_mutex_t)PTHREAD_MUTEX_INITIALIZER;
    f->cond = (pthread_cond_t)PTHREAD_COND_INITIALIZER;
    f->cond_vide = (pthread_cond_t)PTHREAD_COND_INITIALIZER;
}
void enfiler(file* f, requete req) {
    if (!file_pleine(*f)) {
        f->req[f->queue] = req;
        f->queue = (f->queue + 1) % f->longueur;
    }
}

requete defiler(file *f) {
    requete r;
    if (!file_vide(*f)) {
        r = f->req[f->tete];
        f->tete = (f->tete + 1) % f->longueur;
    }
    return r;
}