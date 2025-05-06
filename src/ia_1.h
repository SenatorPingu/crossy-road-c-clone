#ifndef IA_1_H
#define IA_1_H
#include "regles.h"
// Structure pour représenter un nœud dans l'algorithme A*
typedef struct Node {
    coord position;
    int ticks;         // Le temps écoulé depuis le début de la recherche
    int g;             // Coût du chemin depuis le départ
    int h;             // Estimation heuristique jusqu'à l'objectif
    int f;             // Score total (g + h)
    int direction;     // Direction prise pour arriver à ce nœud
    struct Node *parent;
} Node;

// Structure pour la liste ouverte/fermée
typedef struct {
    Node **nodes;
    int capacity;
    int size;
} NodeList;

int heuristique(coord a, coord b);
Node *create_node(coord position, int ticks, int g, int h, int direction, Node *parent);
NodeList *create_node_list(int capacity);
void add_to_list(NodeList *list, Node *node);
Node *get_lowest_f_node(NodeList *openList);
int node_in_list(NodeList *list, coord position, int ticks);
int *reconstruct_path(Node *node, int *path_length);
int *find_path(map *gameMap, coord start, coord goal, int max_ticks, int *path_length);
void play_ia(map *gameMap);
void free_node_list(NodeList *list);

#endif