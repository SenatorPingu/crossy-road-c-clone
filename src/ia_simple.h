#ifndef IA_SIMPLE_H
#define IA_SIMPLE_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "regles.h"

// ========== STRUCTURE DE NŒUD ==========
typedef struct Node {
    coord position;
    int ticks;
    double g;           // Coût depuis le départ
    double f;           // g + heuristique
    int direction;      // Action pour arriver ici
    struct Node *parent;
} Node;
// ========== FONCTIONS DE GESTION DES LISTES ==========
void add_to_open(Node *node);
void add_to_closed(Node *node);
Node *find_best_in_open();
void remove_from_open(Node *to_remove);
Node *find_in_closed(coord pos, int ticks);
// ========== FONCTIONS PRINCIPALES ==========
int *find_path_simple(map *gameMap, int max_ticks, int *path_length);
// ========== FONCTIONS UTILITAIRES ==========
double heuristique_simple(coord a);
Node *create_node_simple(coord pos, int ticks, double g, int direction, Node *parent);
// ========== FONCTIONS DE RECONSTRUCTION ==========
int *reconstruct_path_simple(Node *goal, int *length);
// ========== FONCTIONS DE SÉCURITÉ ==========
int is_move_safe(map *gameMap, coord from, coord to, int action, int ticks);
// ========== FONCTIONS DE DÉPLACEMENT ==========
// ========== FONCTIONS D'affichage ==========
void print_path_simple(int *path, int length);

#endif
