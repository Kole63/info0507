#include "parking.h"
Parking *p;

void* routine_voitures(void* args) {

    int id = *(int*)args;

    entrer_parking(p, id);

    int wait = rand() % 3 + 1;

    sleep(wait);

    quitter_parking(p,id);
    
    return NULL;
}


int main() {
    p = malloc(sizeof(Parking));
    initialiser_parking(p);
    int ids[NB_VOITURES];
    pthread_t th[NB_VOITURES];
    
    for(int i = 0; i < NB_VOITURES; i++) {
        ids[i] = i + 1;
        pthread_create(&th[i],NULL,&routine_voitures,&ids[i]);
    }

    printf("je suis arrivée ici !!!\n");

    for(int i = 0; i < NB_VOITURES; i++) {
        pthread_join(th[i],NULL);
    }

    detruire_parking(p);

    free(p);
    return EXIT_SUCCESS;
}