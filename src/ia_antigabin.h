#ifndef IA_ANTIGABIN_H
#define IA_ANTIGABIN_H

#include "regles.h"
#include "conventions.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <limits.h>
#include <math.h>
#include <string.h>

// Taille maximale pour les séquences de directions testées
#define MAX_SEQUENCE_LENGTH 30
#define MAX_TICKS 150

// Structure pour représenter un nœud dans l'algorithme A*
typedef struct AStarNode {
    coord position;           // Position courante
    int ticks;               // Temps de simulation
    int *directions;         // Séquence de directions pour arriver ici
    int directions_length;   // Longueur de la séquence
    double g_cost;           // Coût depuis le départ
    double h_cost;           // Heuristique vers l'objectif
    double f_cost;           // Coût total (g + h)
    struct AStarNode *parent; // Nœud parent
    struct AStarNode *next;   // Pour le chaînage dans la table de hachage
} AStarNode;

// Structure pour la liste ouverte (min-heap)
typedef struct OpenList {
    AStarNode **nodes;
    int capacity;
    int size;
} OpenList;

// Structure pour la liste fermée (table de hachage)
#define HASH_TABLE_SIZE 1024
typedef struct ClosedList {
    AStarNode **buckets;
    int size;
} ClosedList;

// Structure pour stocker les nœuds alloués (pour la libération mémoire)
typedef struct NodePool {
    AStarNode **nodes;
    int capacity;
    int count;
} NodePool;

// Prototypes des fonctions
AStarNode* create_astar_node(coord position, int ticks, int *directions, int dir_length, 
                            double g_cost, double h_cost, AStarNode *parent);
OpenList* create_open_list(int capacity);
ClosedList* create_closed_list(void);
NodePool* create_node_pool(int capacity);

void open_list_push(OpenList *list, AStarNode *node);
AStarNode* open_list_pop(OpenList *list);
bool open_list_is_empty(OpenList *list);

unsigned int hash_position(coord pos, int ticks);
void closed_list_add(ClosedList *list, AStarNode *node);
AStarNode* closed_list_find(ClosedList *list, coord position, int ticks);

double calculate_heuristic(coord from, coord to);
double calculate_enhanced_heuristic(map *gameMap, coord from, coord to, int ticks);
bool is_potential_deadlock(map *gameMap, coord position, int ticks);
int evaluate_movement_freedom(map *gameMap, coord position, int ticks);
bool will_lead_to_deadlock(map *gameMap, coord start, int direction, int current_ticks, int lookahead);
bool is_goal_reached(coord current, coord goal);

int* reconstruct_path_directions(AStarNode *goal_node, int *path_length);
bool is_valid_direction_sequence(map *gameMap, coord start, int *directions, 
                                int length, int start_ticks);

int* astar_find_path(map *gameMap, coord start, coord goal, int max_ticks, int *path_length);

void pool_add_node(NodePool *pool, AStarNode *node);
void cleanup_astar_memory(OpenList *open_list, ClosedList *closed_list, NodePool *pool);

// Fonction principale de l'IA
int get_next_direction_antigabin(map *gameMap, coord start, coord goal, int current_ticks);

#endif // IA_ANTIGABIN_H