#include "ia_antigabin.h"

/**
 * @brief Crée un nouveau nœud A* avec une séquence de directions.
 */
AStarNode* create_astar_node(coord position, int ticks, int *directions, int dir_length, 
                            double g_cost, double h_cost, AStarNode *parent) {
    AStarNode *node = malloc(sizeof(AStarNode));
    if (!node) return NULL;
    
    node->position = position;
    node->ticks = ticks;
    node->directions_length = dir_length;
    node->g_cost = g_cost;
    node->h_cost = h_cost;
    node->f_cost = g_cost + h_cost;
    node->parent = parent;
    node->next = NULL;
    
    // Copier la séquence de directions
    if (dir_length > 0 && directions) {
        node->directions = malloc(dir_length * sizeof(int));
        if (node->directions) {
            memcpy(node->directions, directions, dir_length * sizeof(int));
        }
    } else {
        node->directions = NULL;
    }
    
    return node;
}

/**
 * @brief Crée une liste ouverte (min-heap) pour l'algorithme A*.
 */
OpenList* create_open_list(int capacity) {
    OpenList *list = malloc(sizeof(OpenList));
    if (!list) return NULL;
    
    list->nodes = malloc(capacity * sizeof(AStarNode*));
    if (!list->nodes) {
        free(list);
        return NULL;
    }
    
    list->capacity = capacity;
    list->size = 0;
    return list;
}

/**
 * @brief Crée une liste fermée (table de hachage).
 */
ClosedList* create_closed_list(void) {
    ClosedList *list = malloc(sizeof(ClosedList));
    if (!list) return NULL;
    
    list->buckets = calloc(HASH_TABLE_SIZE, sizeof(AStarNode*));
    if (!list->buckets) {
        free(list);
        return NULL;
    }
    
    list->size = HASH_TABLE_SIZE;
    return list;
}

/**
 * @brief Crée un pool pour stocker les nœuds alloués.
 */
NodePool* create_node_pool(int capacity) {
    NodePool *pool = malloc(sizeof(NodePool));
    if (!pool) return NULL;
    
    pool->nodes = malloc(capacity * sizeof(AStarNode*));
    if (!pool->nodes) {
        free(pool);
        return NULL;
    }
    
    pool->capacity = capacity;
    pool->count = 0;
    return pool;
}

/**
 * @brief Ajoute un nœud au pool pour le suivi mémoire.
 */
void pool_add_node(NodePool *pool, AStarNode *node) {
    if (pool && pool->count < pool->capacity) {
        pool->nodes[pool->count++] = node;
    }
}

/**
 * @brief Fonction de remontée dans le min-heap.
 */
static void heap_sift_up(OpenList *list, int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (list->nodes[index]->f_cost >= list->nodes[parent]->f_cost) break;
        
        AStarNode *temp = list->nodes[index];
        list->nodes[index] = list->nodes[parent];
        list->nodes[parent] = temp;
        index = parent;
    }
}

/**
 * @brief Fonction de descente dans le min-heap.
 */
static void heap_sift_down(OpenList *list, int index) {
    while (true) {
        int smallest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        
        if (left < list->size && list->nodes[left]->f_cost < list->nodes[smallest]->f_cost) {
            smallest = left;
        }
        if (right < list->size && list->nodes[right]->f_cost < list->nodes[smallest]->f_cost) {
            smallest = right;
        }
        
        if (smallest == index) break;
        
        AStarNode *temp = list->nodes[index];
        list->nodes[index] = list->nodes[smallest];
        list->nodes[smallest] = temp;
        index = smallest;
    }
}

/**
 * @brief Ajoute un nœud à la liste ouverte (min-heap).
 */
void open_list_push(OpenList *list, AStarNode *node) {
    if (!list || list->size >= list->capacity) return;
    
    list->nodes[list->size] = node;
    heap_sift_up(list, list->size);
    list->size++;
}

/**
 * @brief Retire et retourne le nœud avec le plus petit f_cost.
 */
AStarNode* open_list_pop(OpenList *list) {
    if (!list || list->size == 0) return NULL;
    
    AStarNode *min_node = list->nodes[0];
    list->nodes[0] = list->nodes[list->size - 1];
    list->size--;
    
    if (list->size > 0) {
        heap_sift_down(list, 0);
    }
    
    return min_node;
}

/**
 * @brief Vérifie si la liste ouverte est vide.
 */
bool open_list_is_empty(OpenList *list) {
    return !list || list->size == 0;
}

/**
 * @brief Calcule le hash d'une position et d'un temps.
 */
unsigned int hash_position(coord pos, int ticks) {
    unsigned int hash = 0;
    hash = (unsigned int)(pos.x * 73856093) ^ (unsigned int)(pos.y * 19349663) ^ (ticks * 83492791);
    return hash % HASH_TABLE_SIZE;
}

/**
 * @brief Ajoute un nœud à la liste fermée.
 */
void closed_list_add(ClosedList *list, AStarNode *node) {
    if (!list || !node) return;
    
    unsigned int hash = hash_position(node->position, node->ticks);
    node->next = list->buckets[hash];
    list->buckets[hash] = node;
}

/**
 * @brief Cherche un nœud dans la liste fermée.
 */
AStarNode* closed_list_find(ClosedList *list, coord position, int ticks) {
    if (!list) return NULL;
    
    unsigned int hash = hash_position(position, ticks);
    AStarNode *current = list->buckets[hash];
    
    while (current) {
        if (current->position.x == position.x && 
            current->position.y == position.y && 
            current->ticks == ticks) {
            return current;
        }
        current = current->next;
    }
    
    return NULL;
}

/**
 * @brief Calcule l'heuristique (distance de Manhattan).
 */
double calculate_heuristic(coord from, coord to) {
    return fabs(to.x - from.x) + fabs(to.y - from.y);
}

/**
 * @brief Calcule une heuristique améliorée qui prend en compte la sécurité.
 */
double calculate_enhanced_heuristic(map *gameMap, coord from, coord to, int ticks) {
    double distance = calculate_heuristic(from, to);
    
    // Ajouter un bonus de sécurité si la position est sûre
    int safety = is_valid(gameMap, from, ticks);
    if (safety == 1) { // Position sûre
        distance -= 0.1; // Petit bonus pour les positions sûres
    } else if (safety == 0) { // Position mortelle
        distance += 10.0; // Grande pénalité pour les positions mortelles
    } else if (safety == 2) { // Position bloquée
        distance += 5.0; // Pénalité modérée pour les positions bloquées
    }
    
    return distance;
}

/**
 * @brief Vérifie si l'objectif est atteint.
 */
bool is_goal_reached(coord current, coord goal) {
    double distance = calculate_heuristic(current, goal);
    return distance < 1.0; // Tolérance pour les coordonnées flottantes
}

/**
 * @brief Vérifie si une séquence de directions est valide en utilisant les fonctions du moteur.
 */
bool is_valid_direction_sequence(map *gameMap, coord start, int *directions, 
                                int length, int start_ticks) {
    if (!gameMap || !directions || length <= 0) return false;
    
    // Utiliser directions_to_coords pour simuler le chemin
    coord *path = directions_to_coords(gameMap, &start, directions, length);
    if (!path) return false;
    
    // Vérifier chaque position du chemin avec is_valid
    for (int i = 0; i < length; i++) {
        int validation_result = is_valid(gameMap, path[i], start_ticks + i);
        if (validation_result <= 0) { // 0 = mortel, -1 = inconnu
            free(path);
            return false;
        }
    }
    
    free(path);
    return true;
}

/**
 * @brief Reconstruit le chemin de directions depuis le nœud objectif.
 */
int* reconstruct_path_directions(AStarNode *goal_node, int *path_length) {
    if (!goal_node || !path_length) return NULL;
    
    *path_length = goal_node->directions_length;
    if (*path_length <= 0) return NULL;
    
    int *path = malloc(*path_length * sizeof(int));
    if (!path) return NULL;
    
    memcpy(path, goal_node->directions, *path_length * sizeof(int));
    return path;
}

/**
 * @brief Algorithme A* principal qui teste des séquences de directions.
 */
int* astar_find_path(map *gameMap, coord start, coord goal, int max_ticks, int *path_length) {
    if (!gameMap || !path_length) return NULL;
    
    OpenList *open_list = create_open_list(1000);
    ClosedList *closed_list = create_closed_list();
    NodePool *node_pool = create_node_pool(1000);
    
    if (!open_list || !closed_list || !node_pool) {
        cleanup_astar_memory(open_list, closed_list, node_pool);
        return NULL;
    }
    
    // Créer le nœud initial
    double h_initial = calculate_enhanced_heuristic(gameMap, start, goal, 0);
    AStarNode *start_node = create_astar_node(start, 0, NULL, 0, 0.0, h_initial, NULL);
    if (!start_node) {
        cleanup_astar_memory(open_list, closed_list, node_pool);
        return NULL;
    }
    
    pool_add_node(node_pool, start_node);
    open_list_push(open_list, start_node);
    
    int directions[] = {NORD, EST, SUD, OUEST, ATTENDRE};
    int num_directions = 5;
    
    while (!open_list_is_empty(open_list)) {
        AStarNode *current = open_list_pop(open_list);
        if (!current) break;
        
        // Vérifier si on a atteint l'objectif
        if (is_goal_reached(current->position, goal)) {
            int *result_path = reconstruct_path_directions(current, path_length);
            cleanup_astar_memory(open_list, closed_list, node_pool);
            return result_path;
        }
        
        // Ajouter à la liste fermée
        closed_list_add(closed_list, current);
        
        // Éviter les chemins trop longs
        if (current->ticks >= max_ticks || current->directions_length >= MAX_SEQUENCE_LENGTH) {
            continue;
        }
        
        // Explorer les directions possibles
        for (int i = 0; i < num_directions; i++) {
            int new_direction = directions[i];
            
            // Créer la nouvelle séquence de directions
            int new_length = current->directions_length + 1;
            int *new_directions = malloc(new_length * sizeof(int));
            if (!new_directions) continue;
            
            if (current->directions) {
                memcpy(new_directions, current->directions, current->directions_length * sizeof(int));
            }
            new_directions[current->directions_length] = new_direction;
            
            // Vérifier la validité de la séquence complète
            if (!is_valid_direction_sequence(gameMap, start, new_directions, new_length, 0)) {
                free(new_directions);
                continue;
            }
            
            // Calculer la nouvelle position en utilisant directions_to_coords
            coord *path_coords = directions_to_coords(gameMap, &start, new_directions, new_length);
            if (!path_coords) {
                free(new_directions);
                continue;
            }
            
            coord new_position = path_coords[new_length - 1]; // Dernière position
            int new_ticks = current->ticks + 1;
            
            free(path_coords);
            
            // Vérifier si déjà dans la liste fermée
            if (closed_list_find(closed_list, new_position, new_ticks)) {
                free(new_directions);
                continue;
            }
            
            // Calculer les coûts
            double new_g_cost = current->g_cost + 1.0;
            double new_h_cost = calculate_enhanced_heuristic(gameMap, new_position, goal, new_ticks);
            
            // Créer le nouveau nœud
            AStarNode *new_node = create_astar_node(new_position, new_ticks, new_directions, 
                                                  new_length, new_g_cost, new_h_cost, current);
            
            free(new_directions); // Le nœud a sa propre copie
            
            if (new_node) {
                pool_add_node(node_pool, new_node);
                open_list_push(open_list, new_node);
            }
        }
    }
    
    // Aucun chemin trouvé
    cleanup_astar_memory(open_list, closed_list, node_pool);
    *path_length = 0;
    return NULL;
}

/**
 * @brief Nettoie la mémoire allouée pour l'algorithme A*.
 */
void cleanup_astar_memory(OpenList *open_list, ClosedList *closed_list, NodePool *pool) {
    // Libérer tous les nœuds du pool
    if (pool) {
        for (int i = 0; i < pool->count; i++) {
            if (pool->nodes[i]) {
                if (pool->nodes[i]->directions) {
                    free(pool->nodes[i]->directions);
                }
                free(pool->nodes[i]);
            }
        }
        free(pool->nodes);
        free(pool);
    }
    
    // Libérer la liste ouverte
    if (open_list) {
        free(open_list->nodes);
        free(open_list);
    }
    
    // Libérer la liste fermée
    if (closed_list) {
        free(closed_list->buckets);
        free(closed_list);
    }
}

/**
 * @brief Fonction principale de l'IA Antigabin.
 * Retourne la prochaine direction à prendre.
 */
int get_next_direction_antigabin(map *gameMap, coord start, coord goal, int current_ticks) {
    if (!gameMap) return ATTENDRE;
    
    int path_length = 0;
    int *path = astar_find_path(gameMap, start, goal, MAX_TICKS, &path_length);
    
    if (path && path_length > 0) {
        int next_direction = path[0]; // Première direction du chemin
        free(path);
        return next_direction;
    }
    
    if (path) free(path);
    
    // Aucun chemin trouvé, prioriser la survie immédiate
    // D'abord vérifier si la position actuelle est dangereuse
    int current_safety = is_valid(gameMap, start, current_ticks);
    
    if (current_safety == 0) { // Position actuelle mortelle, mouvement d'urgence requis
        // Essayer toutes les directions sauf ATTENDRE pour échapper au danger
        int emergency_directions[] = {NORD, EST, OUEST, SUD};
        for (int i = 0; i < 4; i++) {
            if (is_valid_move(gameMap, start, emergency_directions[i], current_ticks) == 1) {
                return emergency_directions[i];
            }
        }
    }
    
    // Position actuelle sûre ou aucune échappatoire trouvée, essayer les directions normales
    // Prioriser NORD (progression) mais inclure SUD pour reculer si nécessaire
    int safe_directions[] = {NORD, EST, OUEST, SUD, ATTENDRE};
    for (int i = 0; i < 5; i++) {
        if (is_valid_move(gameMap, start, safe_directions[i], current_ticks) == 1) {
            return safe_directions[i];
        }
    }
    
    return ATTENDRE; // Par défaut
}