#include "ia_simple.h"



// ========== LISTES SIMPLES ==========
Node *open_list = NULL;
Node *closed_list = NULL;

// ========== FONCTIONS UTILITAIRES ==========

//une heuristique simple basée sur la distance de Manhattan
double heuristique_simple(coord a) {
    return fabs(a.x - GOAL.x) + fabs(a.y - GOAL.y);
}

Node *create_node_simple(coord pos, int ticks, double g, int direction, Node *parent) {
    Node *node = malloc(sizeof(Node));
    if (!node) return NULL;
    
    node->position = pos;
    node->ticks = ticks;
    node->g = g;
    node->f = g + heuristique_simple(pos);
    node->direction = direction;
    node->parent = parent;
    return node;
}

// ========== GESTION DES LISTES ==========

void add_to_open(Node *node) {
    node->parent = open_list;
    open_list = node;
}

void add_to_closed(Node *node) {
    node->parent = closed_list;
    closed_list = node;
}

Node *find_best_in_open() {
    if (!open_list) return NULL;
    
    Node *best = open_list;
    Node *current = open_list;
    
    while (current) {
        if (current->f < best->f) {
            best = current;
        }
        current = current->parent;
    }
    return best;
}

void remove_from_open(Node *to_remove) {
    if (open_list == to_remove) {
        open_list = to_remove->parent;
        return;
    }
    
    Node *current = open_list;
    while (current && current->parent != to_remove) {
        current = current->parent;
    }
    
    if (current) {
        current->parent = to_remove->parent;
    }
}

Node *find_in_closed(coord pos, int ticks) {
    Node *current = closed_list;
    while (current) {
        if (current->position.x == pos.x && 
            current->position.y == pos.y && 
            current->ticks == ticks) {
            return current;
        }
        current = current->parent;
    }
    return NULL;
}

Node *find_in_open(coord pos, int ticks) {
    Node *current = open_list;
    while (current) {
        if (current->position.x == pos.x && 
            current->position.y == pos.y && 
            current->ticks == ticks) {
            return current;
        }
        current = current->parent;
    }
    return NULL;
}
// ========== VALIDATION SIMPLE ==========

int is_move_safe(map *gameMap, coord from, coord to, int direction, int ticks) {
    // Vérification de base
    int validity = is_valid_move(gameMap, from, direction, ticks);
    if (validity != 1) return 0;
    
    // Si terrain dangereux, vérifier sécurité future
    if (gameMap->surfaces[(int)roundf(to.y)] == RIVER || 
        gameMap->surfaces[(int)roundf(to.y)] == ROAD || 
        gameMap->surfaces[(int)roundf(to.y)] == RAILS) {
        
        // Vérifier 2 ticks dans le futur
        for (int i = 0; i < 2; i++) {
            if (is_valid_move(gameMap, to, ATTENDRE, ticks + i) == -1) {
                return 0;
            }
        }
    }
    
    return 1;
}

// ========== RECONSTRUCTION DU CHEMIN ==========

int *reconstruct_path_simple(Node *goal, int *length) {
    // Compter la longueur
    int count = 0;
    Node *current = goal;
    while (current && current->parent) {
        count++;
        current = current->parent;
    }
    
    if (count == 0) {
        *length = 0;
        return NULL;
    }
    
    // Créer le chemin
    int *path = malloc(count * sizeof(int));
    if (!path) {
        *length = 0;
        return NULL;
    }
    current = goal;
    for (int i = count - 1; i >= 0; i--) {
        path[i] = current->direction;
        current = current->parent;
    }
    
    *length = count;
    return path;
}

// ========== A* PRINCIPAL ==========

int *find_path_simple(map *gameMap, int max_ticks, int *path_length) {
    *path_length = 0;
    open_list = NULL;
    closed_list = NULL;
    
    // Nœud de départ
    Node *start_node = create_node_simple(gameMap->player, 0, 0.0, -1, NULL);
    if (!start_node) {
        *path_length = 0;
        return NULL;
    }
    add_to_open(start_node);
    
    while (open_list) {
        // Prendre le meilleur nœud
        Node *current = find_best_in_open();
        remove_from_open(current);
        
        // Objectif atteint ?
        if (current->position.x == GOAL.x && current->position.y == GOAL.y) {
            int *path = reconstruct_path_simple(current, path_length);
            
            // Nettoyer la mémoire (simple)
            while (open_list) {
                Node *temp = open_list;
                open_list = open_list->parent;
                free(temp);
            }
            while (closed_list) {
                Node *temp = closed_list;
                closed_list = closed_list->parent;
                free(temp);
            }
            
            return path;
        }
        
        // Restaurer le vrai parent avant d'ajouter aux fermés
        Node *real_parent = current->parent;
        add_to_closed(current);
        current->parent = real_parent; // Restaurer le vrai parent
        
        // Limite de temps
        if (current->ticks >= max_ticks) continue;
        
        // Explorer les voisins
        for (int action = -1; action < 4; action++) {
            coord next_pos = current->position;
            
            switch (action) {
                case NORD: next_pos.y++; break;
                case EST:  next_pos.x++; break;
                case SUD:  next_pos.y--; break;
                case OUEST: next_pos.x--; break;
                default: break; // ATTENDRE
            }
            
            int next_ticks = current->ticks + 1;
            
            // Vérifier sécurité
            if (!is_move_safe(gameMap, current->position, next_pos, action, next_ticks)) {
                continue;
            }
            
            // Calculer coût
            double next_g = current->g + 1.0;
            
            // Déjà exploré ?
            if (find_in_closed(next_pos, next_ticks)) continue;
            
            // Déjà dans open ?
            Node *existing = find_in_open(next_pos, next_ticks);
            if (existing) {
                if (next_g < existing->g) {
                    existing->g = next_g;
                    existing->f = next_g + heuristique_simple(next_pos);
                    existing->parent = current;
                    existing->direction = action;
                }
            } else {
                // Nouveau nœud
                Node *new_node = create_node_simple(next_pos, next_ticks, next_g, action, current);
                if (!new_node) continue;  // C'est bon
                add_to_open(new_node);
            }
        }
    }
    
    // Pas de chemin trouvé
    *path_length = 0;
    // Ajouter ce code pour nettoyer la mémoire
    while (open_list) {
        Node *temp = open_list;
        open_list = open_list->parent;
        free(temp);
    }
    while (closed_list) {
        Node *temp = closed_list;
        closed_list = closed_list->parent;
        free(temp);
    }
    return NULL;
}


//=============== AFFICHAGE DU CHEMIN ==========

void print_path_simple(int *path, int length) {
    if (length == 0) {
        printf("Aucun chemin trouvé.\n");
        return;
    }
    
    printf("Chemin trouvé : ");
    for (int i = 0; i < length; i++) {
        switch (path[i]) {
            case NORD: printf("NORD "); break;
            case EST:  printf("EST "); break;
            case SUD:  printf("SUD "); break;
            case OUEST: printf("OUEST "); break;
            case ATTENDRE: printf("ATTENDRE "); break;
            default: printf("INCONNU ");
        }
    }
    printf("\n");
}
