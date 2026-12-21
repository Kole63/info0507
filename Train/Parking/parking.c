#include "parking.h"

void initialiser_parking(Parking *p) {
    p->places_occupees = 0;

    pthread_mutex_init(&p->mutex, NULL);
    pthread_cond_init(&p->place_disponible, NULL);
}

void entrer_parking(Parking *p, int id) {
    pthread_mutex_lock(&p->mutex);

    while(p->places_occupees >= CAPACITE) {
        pthread_cond_wait(&p->place_disponible, &p->mutex);
    }

    p->places_occupees++;

    pthread_mutex_unlock(&p->mutex);

    printf("J'ai pris la place %d\n",id);


}

void quitter_parking(Parking *p, int id) {
    pthread_mutex_lock(&p->mutex);


    p->places_occupees--;

    pthread_cond_broadcast(&p->place_disponible);

    pthread_mutex_unlock(&p->mutex);

    printf("Je sors du parking %d\n",id);
}

void detruire_parking(Parking *p) {
    pthread_mutex_destroy(&p->mutex);
    pthread_cond_destroy(&p->place_disponible);
}