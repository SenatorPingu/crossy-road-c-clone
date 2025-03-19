#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

//la longueur de la map
#ifndef LENGTH
#define LENGTH 30
#endif

//la largeur de la map
#ifndef WIDTH
#define WIDTH 9
#endif

//Nombre d'obstacles max
#ifndef MAX_OBSTACLES 
#define MAX_OBSTACLES 8
#endif

//case centrale à laisser libre quoiqu'il arrive 
#ifndef FORBIDDEN_INDEX
#define FORBIDDEN_INDEX 4
#endif

//vitesse maximale possible
#ifndef MAX_VELOCITY
#define MAX_VELOCITY 100
#endif

//utilisé pour maintenir les coordonnées du joueur 
typedef struct coord
{
    int x,y;
};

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
};

//position les items au hasard
void place_obstacles(int* line, bool obstacle);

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
