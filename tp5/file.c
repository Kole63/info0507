#include <stdio.h>
#include <stdlib.h>
#include "file.h"



bool file_vide(file f) {
    return f.tete == f.queue;
}
bool file_pleine(file f) {
    return (f.queue + 1) % f.longueur == f.tete;
}
void initialiser_file(file* f, size_t l) {
    f->req = malloc(sizeof(requete[l]));
    f->longueur = l;
    f->tete = 0;
    f->queue = 0;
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