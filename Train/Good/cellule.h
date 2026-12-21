#ifndef CELLULE_H
#define CELLULE_H

typedef struct Cellule {
    int id_sommet;
    struct Cellule *suivant;
    struct Cellule *precedent;

} Cellule;


#endif