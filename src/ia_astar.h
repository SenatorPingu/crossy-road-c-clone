#ifndef IA_ASTAR_H
#define IA_ASTAR_H

#include "map.h"
#include "regles.h"
#include "conventions.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <float.h>

#define TICKS_MAX 300  // Profondeur maximale pour l'algorithme A*

// Structure de nœud pour l'algorithme A*
typedef struct Node {
    coord position;        // Position dans la carte
    int ticks;             // Temps écoulé pour arriver à ce nœud
    double g;              // Coût réel depuis le départ
    double h;              // Heuristique (estimation du coût jusqu'à l'objectif)
    double f;              // Score total (g + h)
    int direction;         // Direction prise pour arriver à ce nœud
    struct Node *parent;   // Nœud parent
    struct Node *next;     // Pointeur pour les listes chaînées
} Node;

// Fonctions principales
/**
 * Trouve un chemin optimal entre la position actuelle et GOAL avec A*
 * @param gameMap La carte du jeu
 * @param max_ticks Le nombre maximum de ticks autorisés
 * @param path_length Pointeur où stocker la longueur du chemin trouvé
 * @return Un tableau des directions à suivre, ou NULL si pas de chemin trouvé
 */
int *find_path_astar(map *gameMap, int *path_length, int tick_start);

/**
 * Affiche un chemin de manière lisible
 * @param path Le chemin à afficher
 * @param length La longueur du chemin
 */
void print_path_astar(int *path, int length);

// Fonctions auxiliaires
double heuristic_astar(coord position);
Node *create_node_astar(coord position, int ticks, double g, double h, int direction, Node *parent);
void add_to_open_astar(Node *node);
void add_to_closed_astar(Node *node);
Node *find_best_in_open_astar(void);
void remove_from_open_astar(Node *node);
Node *find_in_closed_astar(coord position, int ticks);
Node *find_in_open_astar(coord position, int ticks);
int *reconstruct_path_astar(Node *node, int *path_length);
void cleanup_lists_astar(void);
int is_position_safe_astar(map *gameMap, coord position, int ticks, int future_ticks);

#endif // IA_ASTAR_H
