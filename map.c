#include "map.h"

//flag pour l'initialisation unique de l'aléatoire
bool random_initialized = false;

//fonction pour initialiser la seed une seule fois dans tout le programme
void init_seed(){
    if(!random_initialized){
        srand(time(NULL));
        random_initialized = true;
    }
}

void place_items(int* line, bool obstacle){
    //initialisation de la seed
    init_seed();

    //on place des obstacles (voiture, arbre, )
    if(obstacle){
        for(int i=0; i<WIDTH; i++){
            int place = rand()%100;
            if(place<33){
                line[i] = 1; //à remplacer par un rand()%<nombre d'objets>
            }
        }
    }else{ //on place des powerups
        for(int i=0; i<WIDTH; i++){
            int place = rand()%100;
            if(place<10){
                line[i] = 1; //à remplacer par un rand()%<nombre d'objets> 
            }
        }
    }
}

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
    init_seed();
    int velocity = rand()%MAX_VELOCITY;

    //ajout dans le chunk
    c->objects = objects;
    c->powerups = powerups;
    c->velocity = velocity;
    return c;
}

chunk** init_chunks(){
    //on alloue le bon nombre de chunks
    chunk** chunks = malloc(LENGTH*sizeof(chunk*));
    for(int i=0; i<LENGTH; i++){
        //on génère chaque chunk
        chunks[i] = generate_chunk(); 
    }
    return chunks;
}

int* init_surfaces(){

}
