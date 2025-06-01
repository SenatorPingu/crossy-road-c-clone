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

Node *find_best_in_open_astar(void) {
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
    for (int i = -1; i < future_ticks; i++) {
        if (is_valid(gameMap, position, ticks + i) != 1) {
            return 0;
        }
    }
    return 1;
}

int *reconstruct_path_astar(Node *node, int *path_length) {
    int len = 0;
    for (Node *cur = node; cur && cur->parent; cur = cur->parent) len++;
    int *path = malloc(len * sizeof(int));
    if (!path) { *path_length = 0; return NULL; }
    for (int i = len - 1; i >= 0; i--) {
        path[i] = node->direction;
        node = node->parent;
    }
    *path_length = len;
    return path;
}

void cleanup_lists_astar(void) {
    while (open_list) {
        Node *t = open_list;
        open_list = open_list->next;
        free(t);
    }
    while (closed_list) {
        Node *t = closed_list;
        closed_list = closed_list->next;
        free(t);
    }
}

int *find_path_astar(map *gameMap, int *path_length, int tick_start) {
    open_list = closed_list = NULL;
    Node *best_node = NULL;
    double best_dist = DBL_MAX;

    Node *start = create_node_astar(gameMap->player, tick_start, 0.0, heuristic_astar(gameMap->player), -1, NULL);
    if (!start) { *path_length = 0; return NULL; }
    add_to_open_astar(start);

    while (open_list) {
        Node *current = find_best_in_open_astar();
        remove_from_open_astar(current);

        // Au lieu de recalculer l'heuristique, on utilise current->h
        double dist = current->h;
        if (dist < best_dist) {
            best_dist = dist;
            best_node = current;
        }
        
        // CORRECTION: Ajouter à la liste fermée AVANT de tester l'objectif
        add_to_closed_astar(current);

        // objectif atteint ?
        if (dist < 0.1) {
            int *path = reconstruct_path_astar(current, path_length);
            cleanup_lists_astar();
            return path;
        }

        // Limite de ticks
        if (current->ticks >= TICKS_MAX) continue;

        // Tester les 5 directions
        int dirs[5] = {NORD, EST, SUD, OUEST, ATTENDRE};

        // On calcule une seule fois le tick suivant
        int next_ticks = current->ticks + 1;

        // Générer les successeurs
        for (int i = 0; i < 5; i++) {
            int dir = dirs[i];
            // On calcule la position 'next_pos' après ce mouvement
            coord next_pos = current->position;
            switch (dir) {
                case NORD:     next_pos.y++;  break;
                case SUD:      next_pos.y--;  break;
                case EST:      next_pos.x++;  break;
                case OUEST:    next_pos.x--;  break;
                case ATTENDRE: /* ne rien faire */ break;
            }
            //vérifier si la position est le cadre du jeu
            if (next_pos.x < (WIDTH - WIDTH_EXPLOITABLE) / 2 ||
                next_pos.x >= (WIDTH + WIDTH_EXPLOITABLE) / 2 ||
                next_pos.y < 0 || next_pos.y >= LENGTH) {
                continue; // Hors limites, on ignore
            }
            next_pos = correct_position(next_pos, gameMap);
            if (is_position_safe_astar(gameMap, next_pos, next_ticks, 3) != 1)
                continue;

            // Coût g2 + pénalités
            double g2 = current->g + 1.0;
            
            // si déjà fermé, on ignore
            if (find_in_closed_astar(next_pos, next_ticks)) continue;

            // si déjà ouvert, on met à jour si meilleur g
            Node *old = find_in_open_astar(next_pos, next_ticks);
            if (old) {
                if (g2 < old->g) {
                    old->g         = g2;
                    old->f         = g2 + old->h;
                    old->parent    = current;
                    old->direction = dir;
                }
            } else {
                Node *succ = create_node_astar(next_pos, next_ticks, g2,
                                               heuristic_astar(next_pos),
                                               dir, current);
                if (succ) {
                    add_to_open_astar(succ);
                } else {
                    // Échec critique d'allocation - propager l'erreur
                    cleanup_lists_astar();
                    *path_length = 0;
                    return NULL;
                }
            }
        }
    }

    // pas d’objectif accessible, on renvoie approximation
    if (best_node) {
        int *path = reconstruct_path_astar(best_node, path_length);
        cleanup_lists_astar();
        return path;
    }
    cleanup_lists_astar();
    *path_length = 0;
    return NULL;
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
