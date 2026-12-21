#ifndef PARKING_H
#define PARKING_H
#include <stddef.h>

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define CAPACITE 5
#define NB_VOITURES 10

typedef struct {
    int places_occupees;

    pthread_mutex_t mutex;
    pthread_cond_t place_disponible;
} Parking;

void initialiser_parking(Parking *p);

void entrer_parking(Parking *p, int id);

void quitter_parking(Parking *p, int id);

void detruire_parking(Parking *p);

#endif