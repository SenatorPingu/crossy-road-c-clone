#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <stdbool.h>
#include "conventions.h"
#include "data_base.h"

#ifndef MAP_H
#define MAP_H


//données des objets utilisés : leur positions, leur type, et leur nombre
typedef struct data{
    float* positions;
    int* types;
    int size;
}data;


//un chunk contient un tableau qui donne les types d'objets et leur emplacements sur la ligne
// la vitesse en vigueur sur la ligne 
// l'emplacement des powers-ups et pièces (indépendants de la vitesse pour l'instant)
typedef struct chunk{
    data *objects;
    data *powerups;
    int velocity;
}chunk;

//utilisé pour décrire la map 
typedef struct map {
    int *surfaces;
    chunk **chunks;
    coord player;
    int offset_chunk;
    int score;
}map;

//position les items au hasard
void place_items(data *obstacles, data* powerups, int surface, int score);

//génère un chunk de manière purement aléatoire
chunk* generate_chunk(int surface, int score);

//permet de créer les chunks de base pour commencer
chunk** init_chunks(int *surface);

//permet d'initialiser les surfaces de la map
int* init_surfaces();

//permet d'initialiser la map au début de la partie
map* init_map();

//effectue le roulement d'un chunk sur la map
void one_roll(map* m, int score);

//déplace tous les objets sur un chunk
void move_objects_chunk(chunk* c, int surface, int score);

//déplace tous les objets mouvants de la map suivant leur vitesse (troncs, véhicules, train)
void move_objects(map* m, int score);

//affiche un chunk
void print_chunk(chunk* c);

//affiche la map en deux parties, la liste des lignes et les emplacements des objets
void print_map(map* m);

//libère la mémoire allouée pour un chunk
void free_chunk(chunk* c);

//libère la mémoire allouée pour la map
void free_map(map* m );

//crée les chunk de la zone de départ avec un flag pour savoir premier ou suivants
chunk* chunk_start(bool first);

#endif // MAP_H