#include "ia_1.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <limits.h>


// Calcul de la distance de Manhattan entre deux coordonnées
int heuristique(coord a, coord b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

// Crée un nouveau nœud
Node *create_node(coord position, int ticks, int g, int h, int direction, Node *parent) {
    Node *node = malloc(sizeof(Node));
    if (node == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire pour un nœud\n");
        exit(EXIT_FAILURE);
    }
    
    node->position = position;
    node->ticks = ticks;
    node->g = g;
    node->h = h;
    node->f = g + h;
    node->direction = direction;
    node->parent = parent;
    
    return node;
}

// Initialisation de la liste de nœuds
NodeList *create_node_list(int capacity) {
    NodeList *list = malloc(sizeof(NodeList));
    if (list == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire pour la liste de nœuds\n");
        exit(EXIT_FAILURE);
    }
    
    list->nodes = malloc(capacity * sizeof(Node *));
    if (list->nodes == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire pour le tableau de nœuds\n");
        free(list);
        exit(EXIT_FAILURE);
    }
    
    list->capacity = capacity;
    list->size = 0;
    
    return list;
}

// Ajoute un nœud à la liste
void add_to_list(NodeList *list, Node *node) {
    if (list->size >= list->capacity) {
        list->capacity *= 2;
        list->nodes = realloc(list->nodes, list->capacity * sizeof(Node *));
        if (list->nodes == NULL) {
            fprintf(stderr, "Erreur de réallocation mémoire pour la liste de nœuds\n");
            exit(EXIT_FAILURE);
        }
    }
    
    list->nodes[list->size++] = node;
}

// Trouve le nœud avec le score f minimal dans la liste ouverte
Node *get_lowest_f_node(NodeList *openList) {
    if (openList->size == 0) {
        return NULL;
    }
    
    int min_index = 0;
    int min_f = openList->nodes[0]->f;
    
    for (int i = 1; i < openList->size; i++) {
        if (openList->nodes[i]->f < min_f) {
            min_f = openList->nodes[i]->f;
            min_index = i;
        }
    }
    
    Node *node = openList->nodes[min_index];
    
    // Supprime le nœud de la liste ouverte
    openList->nodes[min_index] = openList->nodes[openList->size - 1];
    openList->size--;
    
    return node;
}

// Vérifie si un nœud existe déjà dans une liste avec les mêmes position et temps
// Retourne l'indice si trouvé, -1 sinon
int node_in_list(NodeList *list, coord position, int ticks) {
    for (int i = 0; i < list->size; i++) {
        if (list->nodes[i]->position.x == position.x && 
            list->nodes[i]->position.y == position.y && 
            list->nodes[i]->ticks == ticks) {
            return i;
        }
    }
    return -1;
}

// Libère une liste de nœuds et son contenu
void free_node_list(NodeList *list) {
    for (int i = 0; i < list->size; i++) {
        free(list->nodes[i]);
    }
    free(list->nodes);
    free(list);
}

// Construit le chemin en remontant les parents
int *reconstruct_path(Node *node, int *path_length) {
    // Compte la longueur du chemin
    int length = 0;
    Node *current = node;
    while (current != NULL && current->parent != NULL) {
        length++;
        current = current->parent;
    }
    
    // Alloue et remplit le tableau des directions
    int *path = malloc(length * sizeof(int));
    if (path == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire pour le chemin\n");
        exit(EXIT_FAILURE);
    }
    
    current = node;
    for (int i = length - 1; i >= 0; i--) {
        path[i] = current->direction;
        current = current->parent;
    }
    
    *path_length = length;
    return path;
}

// Algorithme A* modifié pour s'approcher au maximum de l'objectif dans la limite des ticks
int *find_path(map *gameMap, coord start, coord goal, int max_ticks, int *path_length) {
    // Création des listes ouverte et fermée
    NodeList *openList = create_node_list(100);
    NodeList *closedList = create_node_list(1000);
    
    // Nœud de départ
    Node *startNode = create_node(start, 0, 0, heuristique(start, goal), -1, NULL);
    add_to_list(openList, startNode);
    
    // Pour garder trace du meilleur nœud trouvé (le plus proche de l'objectif)
    Node *best_node = startNode;
    int min_distance = heuristique(start, goal);
    
    while (openList->size > 0) {
        // Récupère le nœud avec le plus petit score f
        Node *current = get_lowest_f_node(openList);
        
        // Si on atteint l'objectif, on reconstruit le chemin
        if (current->position.x == goal.x && current->position.y == goal.y) {
            int *path = reconstruct_path(current, path_length);
            
            // Nettoyage
            free_node_list(openList);
            free_node_list(closedList);
            
            return path;
        }
        
        // Vérifie si ce nœud est plus proche de l'objectif que le meilleur trouvé jusqu'à présent
        int current_distance = heuristique(current->position, goal);
        if (current_distance < min_distance) {
            min_distance = current_distance;
            best_node = current;
        }
        
        // Ajoute le nœud à la liste fermée
        add_to_list(closedList, current);
        
        // Si on dépasse le nombre maximum de ticks, on passe au nœud suivant
        if (current->ticks >= max_ticks) {
            continue;
        }
        
        // Générer les successeurs (5 actions possibles: attendre, nord, est, sud, ouest)
        for (int action = -1; action < 4; action++) {
            coord next_pos = current->position;
            int next_ticks = current->ticks + 1;
            int direction = action;
            
            // -1 signifie attendre sur place
            if (action >= 0) {
                switch (action) {
                    case NORD: next_pos.y--; break;
                    case EST:  next_pos.x++; break;
                    case SUD:  next_pos.y++; break;
                    case OUEST: next_pos.x--; break;
                }
            }
            
            // Vérifie si le mouvement est valide
            if (action == -1 || is_valid_move(gameMap, current->position, action, current->ticks)) {
                // Vérifie si la nouvelle position est valide en tenant compte des obstacles futurs
                if (is_valid(gameMap, next_pos, next_ticks)) {
                    // Calcul du coût g
                    int next_g = current->g + 1;
                    
                    // Vérifie si le nœud est déjà dans la liste fermée
                    int closed_idx = node_in_list(closedList, next_pos, next_ticks);
                    if (closed_idx != -1 && next_g >= closedList->nodes[closed_idx]->g) {
                        continue; // Ne pas réexplorer ce nœud
                    }
                    
                    // Vérifie si le nœud est déjà dans la liste ouverte
                    int open_idx = node_in_list(openList, next_pos, next_ticks);
                    if (open_idx == -1) {
                        // Crée un nouveau nœud
                        int h = heuristique(next_pos, goal);
                        Node *next_node = create_node(next_pos, next_ticks, next_g, h, direction, current);
                        add_to_list(openList, next_node);
                    } else if (next_g < openList->nodes[open_idx]->g) {
                        // Met à jour le nœud existant
                        openList->nodes[open_idx]->g = next_g;
                        openList->nodes[open_idx]->f = next_g + openList->nodes[open_idx]->h;
                        openList->nodes[open_idx]->parent = current;
                        openList->nodes[open_idx]->direction = direction;
                    }
                }
            }
        }
    }
    
    // Si on n'a pas atteint l'objectif exact mais qu'on a trouvé un nœud qui s'en rapproche
    if (best_node != startNode) {
        int *path = reconstruct_path(best_node, path_length);
        free_node_list(openList);
        free_node_list(closedList);
        return path;
    }
    
    // Pas de chemin trouvé du tout
    *path_length = 0;
    free_node_list(openList);
    free_node_list(closedList);
    return NULL;
}



void play_ia(map *gameMap) {
    int ticks_max = 50;
    int path_index = 0;
    int *path = NULL;
    int path_length = 0;
    
    while (1) {
        // Recalculer le chemin si nécessaire
        if (path_index >= path_length) {
            if (path != NULL) {
                free(path);
            }
            
            coord goal = {WIDTH / 2, 0};
            path = find_path(gameMap, gameMap->player, goal, ticks_max, &path_length);
            
            if (path == NULL || path_length == 0) {
                break;
            }
        }
        
        // Exécuter le prochain mouvement
        int move = path[path_index];
        path_index++;

        if (move != -1) {
            play(gameMap, move);
        }
        
    // Libérer la mémoire
    if (path != NULL) {
        free(path);
    }
}




