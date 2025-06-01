#ifndef IA_1_H
#define IA_1_H
#include "regles.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <limits.h>
#include "affichage.h"


// profondeur
#define TICKS_MAX 300
// Structure d'un nœud pour l'algorithme A*
typedef struct Node {
    coord position;    // Position x,y dans la grille
    int ticks;         // Moment temporel
    double g;          // Coût du chemin depuis le départ
    double h;          // Heuristique (distance estimée à l'arrivée)
    double f;          // f = g + h (coût total estimé)
    int direction;     // Direction prise pour arriver à ce nœud
    struct Node *parent; // Nœud parent (pour reconstruire le chemin)
    struct Node *next;   // Pour le chaînage dans la table de hachage
} Node;

// Structure pour la table de hachage (liste fermée)
#define HASH_SIZE 1024
typedef struct {
    Node **buckets;
    int size;
} HashTable;

// Structure pour le min-heap (liste ouverte)
typedef struct {
    Node **nodes;
    int capacity;
    int size;
} MinHeap;

//track des noeuds
typedef struct {
    Node **nodes;
    int capacity;
    int count;
} NodeTracker;

// Prototypes de fonctions
double heuristique(coord a);
Node *create_node(coord position, int ticks, double g, double h, int direction, Node *parent);
HashTable *create_hash_table(void);
void hash_add(HashTable *table, Node *node);
Node *hash_find(HashTable *table, coord position, int ticks);
MinHeap *create_min_heap(int capacity);
void heap_push(MinHeap *heap, Node *node);
Node *heap_pop(MinHeap *heap);
int *reconstruct_path(Node *node, int *path_length);
int *find_path(map *gameMap, int *path_length);
void print_path(int *path, int length);
NodeTracker* create_node_tracker(int initial_capacity);
void track_node(NodeTracker *tracker, Node *node);
void cleanup_memory_with_tracker(MinHeap *heap, HashTable *closed, HashTable *open, NodeTracker *tracker);
int heap_find_index(MinHeap *heap, coord position, int ticks);
void heap_sift_up(MinHeap *heap, int index);
void heap_update(MinHeap *heap, coord position, int ticks, double new_f);
void heap_sift_down(MinHeap *heap, int index);
int is_safe(map *gameMap, coord position, int ticks, int future_ticks);
#endif
