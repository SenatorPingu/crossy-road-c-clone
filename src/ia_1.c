#include "ia_1.h"

// fonction h avec la distance de Manhattan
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

// Trouve le nœud avec le score f minimal dans la liste ouverte et le supprime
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

// Vérifie si un nœud existe déjà dans une liste avec les mêmes position et temps(ticks)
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

// Libère une liste de nœuds et son contenu de manière clean
void free_node_list(NodeList *list) {
    for (int i = 0; i < list->size; i++) {
        free(list->nodes[i]);
    }
    free(list->nodes);
    free(list);
}

// construit le chemin d'action
int *reconstruct_path(Node *node, int *path_length) {
    int length = 0;
    Node *current = node;
    while (current != NULL && current->parent != NULL) {
        length++;
        current = current->parent;
    }
    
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

// Algorithme A*(avec ticks et approximation)
int *find_path(map *gameMap, coord start, coord goal, int max_ticks, int *path_length) {
    NodeList *openList = create_node_list(100);
    NodeList *closedList = create_node_list(1000);
    
    Node *startNode = create_node(start, 0, 0, heuristique(start, goal), -1, NULL);
    add_to_list(openList, startNode);
    
    Node *best_node = startNode;
    int min_distance = heuristique(start, goal);
    
    while (openList->size > 0) {
        Node *current = get_lowest_f_node(openList);
    
        if (current->position.x == goal.x && current->position.y == goal.y) { // Si on atteint l'objectif
            int *path = reconstruct_path(current, path_length);
            free_node_list(openList);
            free_node_list(closedList);
            return path;
        }
        int current_distance = heuristique(current->position, goal);
        if (current_distance < min_distance) {
            min_distance = current_distance;
            best_node = current;
        }
        add_to_list(closedList, current);
        
        if (current->ticks >= max_ticks) { // Si le temps est dépassé on passe au suivant
            continue;
        }
        
        for (int action = -1; action < 4; action++) {//5 actions possibles: attendre, nord, est, sud, ouest
            coord next_pos = current->position;
            int next_ticks = current->ticks + 1;
            int direction = action;
            switch (action) {
                case NORD:
                    next_pos.y++;
                    break;
                case EST:
                    next_pos.x++;
                    break;
                case SUD:
                    next_pos.y--;
                    break;
                case OUEST:
                    next_pos.x--;
                    break;
                default:
                    break;
            }
            
            if (is_valid(gameMap, next_pos, next_ticks) == 1 && is_valid(gameMap, next_pos, next_ticks + 1) == 1 && is_valid(gameMap, next_pos, next_ticks - 1) == 1) {
                int next_g = current->g + 1; //cout de 1 pour chaque mouvement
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
    
    if (best_node != startNode) {//approximation
        int *path = reconstruct_path(best_node, path_length);
        free_node_list(openList);
        free_node_list(closedList);
        return path;
    }
    
    *path_length = 0; // Aucun chemin trouvé
    free_node_list(openList);
    free_node_list(closedList);
    return NULL;
}

void print_path(int *path, int length) {
    for (int i = 0; i < length; i++) {
        switch (path[i]) {
            case NORD: printf("NORD "); break;
            case EST:  printf("EST "); break;
            case SUD:  printf("SUD "); break;
            case OUEST: printf("OUEST "); break;
            default:   printf("ATTENDRE "); break;
        }
    }
    printf("\n");
}



int main()
{
   
    // Création de la map
    map *m = init_map();
    int game_over = 0;
    int score = 0;
    int ticks_max = 300;
    int path_index = 0;
    int *path = NULL;
    int path_length = 0;

    // Boucle principale du jeu
    while (!game_over)
    {
        // Déplacement automatique des objets à chaque tick
        move_objects(m, score);



        if (path_index >= path_length) {
            if (path != NULL) {
                free(path);
            }
            path_index = 0;
            path = find_path(m, m->player, GOAL, ticks_max, &path_length);
            
            if (path == NULL || path_length == 0) {
                break;
            }
            print_path(path, path_length);
        }
        
        int move = path[path_index];
        path_index++;

        if (move != ATTENDRE)
        {
            int res = play(m, move);
            if (res == 1)
            {
               printf("mouvement reussi\n");
            }
            
            else
            {
                game_over = 1;
                printf("mouvement echoue\n");
            }
        }
    }

    // Libération de la mémoire
    printf("Sauce barbecue\n");
    free_map(m);
    if (path != NULL) {
        free(path);
    }
    return 0;
}
