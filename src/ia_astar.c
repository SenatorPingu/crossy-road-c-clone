#include "ia_astar.h"

static Node *open_list = NULL;   
static Node *closed_list = NULL; 

double heuristic_astar(coord position) {
    return fabs(position.x - GOAL.x) + fabs(position.y - GOAL.y);
}

Node *create_node_astar(coord position, int ticks, double g, double h, int direction, Node *parent) {
    Node *node = malloc(sizeof(Node));
    if (!node) return NULL;
    node->position  = position;
    node->ticks     = ticks;
    node->g         = g;
    node->h         = h;
    node->f         = g + h;
    node->direction = direction;
    node->parent    = parent;
    node->next      = NULL;
    return node;
}

void add_to_open_astar(Node *node) {
    if (!open_list) {
        open_list = node;
        return;
    }
    if (node->f < open_list->f) {
        node->next = open_list;
        open_list = node;
        return;
    }
    Node *cur = open_list;
    while (cur->next && cur->next->f <= node->f) cur = cur->next;
    node->next    = cur->next;
    cur->next     = node;
}

void add_to_closed_astar(Node *node) {
    node->next = closed_list;
    closed_list = node;
}

Node *find_best_in_open_astar() {
    return open_list;
}

void remove_from_open_astar(Node *node) {
    if (!open_list) return;
    if (open_list == node) {
        open_list = open_list->next;
        return;
    }
    Node *cur = open_list;
    while (cur->next && cur->next != node) cur = cur->next;
    if (cur->next) cur->next = cur->next->next;
}

Node *find_in_closed_astar(coord position, int ticks) {
    for (Node *cur = closed_list; cur; cur = cur->next) {
        if (cur->ticks == ticks &&
            cur->position.x == position.x &&
            cur->position.y == position.y)
            return cur;
    }
    return NULL;
}

Node *find_in_open_astar(coord position, int ticks) {
    for (Node *cur = open_list; cur; cur = cur->next) {
        if (cur->ticks == ticks &&
            cur->position.x == position.x &&
            cur->position.y == position.y)
            return cur;
    }
    return NULL;
}

int is_position_safe_astar(map *gameMap, coord position, int ticks, int future_ticks) {
    for (int i = 0; i < future_ticks; i++) {
        if (is_valid(gameMap, position, ticks + i) != 1) {
            return 0;
        }
    }
    return 1;
}

int *find_path_astar(map *gameMap, int max_ticks, int *path_length) {
    open_list = closed_list = NULL;
    Node *best_node = NULL;
    double best_dist = DBL_MAX;

    Node *start = create_node_astar(gameMap->player, 0, 0.0, heuristic_astar(gameMap->player), -1, NULL);
    if (!start) { 
        *path_length = 0; 
        return NULL; 
    }
    add_to_open_astar(start);

    while (open_list) {
        Node *current = find_best_in_open_astar();
        remove_from_open_astar(current);
        
        // CORRECTION 1: Ajouter immédiatement à closed pour éviter les fuites
        add_to_closed_astar(current);
        
        double dist = heuristic_astar(current->position);
        if (dist < best_dist) {
            best_dist = dist;
            best_node = current;
        }
        
        // objectif atteint ?
        if (dist < 0.1) {
            // CORRECTION 2: Reconstruire AVANT cleanup
            int *path = reconstruct_path_astar(current, path_length);
            cleanup_lists_astar();
            
            // CORRECTION 3: Limiter la taille pour éviter buffer overflow
            if (path && *path_length > 30) {
                printf("Chemin tronqué de %d à 30 coups\n", *path_length);
                *path_length = 30;
            }
            
            return path;
        }
        
        if (current->ticks >= max_ticks) continue;

        // Explorer les successeurs
        int dirs[5] = {NORD, EST, SUD, OUEST, ATTENDRE};
        for (int i = 0; i < 5; i++) {
            int direction = dirs[i];
            
            if (is_valid_move(gameMap, current->position, direction, current->ticks + 1) != 1)
                continue;
            
            coord next_pos = current->position;
            switch (direction) {
                case NORD:      next_pos.y++; break;
                case SUD:       next_pos.y--; break;
                case EST:       next_pos.x++; break;
                case OUEST:     next_pos.x--; break;
                case ATTENDRE:  break;
            }
            
            if (!is_position_safe_astar(gameMap, next_pos, current->ticks + 1, 3))
                continue;
            
            double g2 = current->g + 1.0;
            double h2 = heuristic_astar(next_pos);

            if (find_in_closed_astar(next_pos, current->ticks + 1)) continue;
            
            Node *old = find_in_open_astar(next_pos, current->ticks + 1);
            if (old) {
                if (g2 < old->g) {
                    old->g = g2;
                    old->f = g2 + h2;
                    old->parent = current;
                    old->direction = direction;
                }
            } else {
                // CORRECTION 4: Vérifier l'allocation avant ajout
                Node *succ = create_node_astar(next_pos, current->ticks + 1, g2, h2, direction, current);
                if (succ) {
                    add_to_open_astar(succ);
                }
                // Si create_node_astar échoue, pas de fuite car succ == NULL
            }
        }
    }

    // CORRECTION 5: Cleanup garanti même en cas d'échec
    int *result_path = NULL;
    int result_length = 0;
    
    if (best_node) {
        result_path = reconstruct_path_astar(best_node, &result_length);
        
        // Limiter la taille pour éviter buffer overflow
        if (result_path && result_length > 30) {
            printf("Chemin approximatif tronqué de %d à 30 coups\n", result_length);
            result_length = 30;
        }
    }
    
    cleanup_lists_astar();
    *path_length = result_length;
    return result_path;
}

// CORRECTION 6: Reconstruction robuste
int *reconstruct_path_astar(Node *node, int *path_length) {
    if (!node) {
        *path_length = 0;
        return NULL;
    }
    
    // Compter en excluant le nœud de départ (direction = -1)
    int len = 0;
    for (Node *cur = node; cur && cur->parent; cur = cur->parent) {
        len++;
    }
    
    if (len == 0) {
        *path_length = 0;
        return NULL;
    }
    
    int *path = malloc(len * sizeof(int));
    if (!path) { 
        *path_length = 0; 
        return NULL; 
    }
    
    // Remplir en excluant le nœud de départ
    Node *current = node;
    for (int i = len - 1; i >= 0 && current && current->parent; i--) {
        path[i] = current->direction;
        current = current->parent;
    }
    
    *path_length = len;
    return path;
}

// CORRECTION 7: Cleanup plus robuste
void cleanup_lists_astar() {
    // Nettoyer open_list
    while (open_list) {
        Node *temp = open_list;
        open_list = open_list->next;
        free(temp);
    }
    
    // Nettoyer closed_list  
    while (closed_list) {
        Node *temp = closed_list;
        closed_list = closed_list->next;
        free(temp);
    }
    
    // Réinitialiser les pointeurs
    open_list = NULL;
    closed_list = NULL;
}

void print_path_astar(int *path, int length) {
    if (!path || length <= 0) {
        printf("Aucun chemin trouvé.\n");
        return;
    }
    printf("Chemin (%d coups): ", length);
    for (int i = 0; i < length; i++) {
        switch (path[i]) {
            case NORD:     printf("NORD ");    break;
            case EST:      printf("EST ");     break;
            case SUD:      printf("SUD ");     break;
            case OUEST:    printf("OUEST ");   break;
            case ATTENDRE: printf("ATTENDRE ");break;
            default:       printf("? ");       break;
        }
    }
    printf("\n");
}