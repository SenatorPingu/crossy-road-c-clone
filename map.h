#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include "conventions.h"


//un chunk contient un tableau qui donne les types d'objets et leur emplacements sur la ligne
// la vitesse en vigueur sur la ligne 
// l'emplacement des powers-ups et pièces (indépendants de la vitesse pour l'instant)
typedef struct chunk{
    int* objects;
    int velocity;
    int* powerups;
}chunk;

//utilisé pour décrire la map 
typedef struct map {
    int* surfaces;
    chunk* obstacles; 
    coord player;
}map;

//position les items au hasard
void place_items(int* line, bool obstacle);

//génère un chunk de manière purement aléatoire
chunk* generate_chunk();

//permet de créer la map de base pour démarrer
chunk* init_map();

//effectue le roulement d'un chunk sur la map
void one_roll(map m, chunk c);

//affiche un chunk
void print_chunk(chunk* c);

//affiche la map en deux parties, la liste des lignes et les emplacements des objets
void print_map(map m);
