#include "map.h"

chunk* generate_chunk(){
    //on alloue la mémoire pour les composantes du chunk
    int* objects = calloc(WIDTH,sizeof(int));
    int* powerups = calloc(WIDTH,sizeof(int));

    //on alloue la mémoire pour le chunk
    chunk* c = malloc(sizeof(chunk));

    //placement des items
    place_items(objects,true);
    place_items(powerups,false);

    //initialisation aléatoire
    srand(time(NULL));
    int velocity = rand()%MAX_VELOCITY;

    //ajout dans le chunk
    c->objects = objects;
    c->powerups = powerups;
    c->velocity = velocity;
    return c;
}