#include "ia_1.h"
#include <stdlib.h>
#include <stdio.h>

// Fonction heuristique pour A* (distance de Manhattan)
double heuristique(coord a, coord b) {
    return (double)(fabs(a.x - b.x) + fabs(a.y - b.y));
}

//creer un nœud pour l'algorithme A* selon la structure du .h
Node *create_node(coord position, int ticks, double g, double h, int direction, Node *parent) {
    Node *node = malloc(sizeof(Node));
    if (!node) {
        fprintf(stderr, "Erreur d'allocation mémoire\n");
        exit(EXIT_FAILURE);
    }
    
    node->position = position;
    node->ticks = ticks;
    node->g = g;
    node->h = h;
    node->f = g + h;
    node->direction = direction;
    node->parent = parent;
    node->next = NULL; // Pour chaînage dans hash table
    
    return node;
}

// Fonctions pour la table de hachage avec des nombres premiers pour éviter les collisions
unsigned int hash(coord position, int ticks) {
    int x = (int)position.x;
    int y = (int)position.y;
    return ((x * 73856093) ^ (y * 19349663) ^ (ticks * 83492791)) & (HASH_SIZE - 1);
}

HashTable *create_hash_table(void) {
    HashTable *table = malloc(sizeof(HashTable));
    if (!table) exit(EXIT_FAILURE);
    
    table->buckets = calloc(HASH_SIZE, sizeof(Node*));
    if (!table->buckets) {
        free(table);
        exit(EXIT_FAILURE);
    }
    
    table->size = 0;
    return table;
}

// Ajoute un nœud à la table de hachage
void hash_add(HashTable *table, Node *node) {
    unsigned int index = hash(node->position, node->ticks);
    node->next = table->buckets[index];
    table->buckets[index] = node;
    table->size++;
}

// Recherche un nœud dans la table de hachage
Node *hash_find(HashTable *table, coord position, int ticks) {
    unsigned int index = hash(position, ticks);
    Node *current = table->buckets[index];
    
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


// Fonctions pour le min-heap permet de creer une liste ouverte
MinHeap *create_min_heap(int capacity) {
    MinHeap *heap = malloc(sizeof(MinHeap));
    if (!heap) exit(EXIT_FAILURE);
    
    heap->nodes = malloc(capacity * sizeof(Node*));
    if (!heap->nodes) {
        free(heap);
        exit(EXIT_FAILURE);
    }
    
    heap->capacity = capacity;
    heap->size = 0;
    return heap;
}

// Ajoute un nœud au min-heap avce la structure d'un arbre binaire
void heap_push(MinHeap *heap, Node *node) {
    if (heap->size >= heap->capacity) {
        heap->capacity *= 2;
        heap->nodes = realloc(heap->nodes, heap->capacity * sizeof(Node*));
        if (!heap->nodes) exit(EXIT_FAILURE);
    }
    
    int i = heap->size++;
    heap->nodes[i] = node;
    
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (heap->nodes[i]->f >= heap->nodes[parent]->f) break;
        
        Node *temp = heap->nodes[i];
        heap->nodes[i] = heap->nodes[parent];
        heap->nodes[parent] = temp;
        i = parent;
    }
}

//retiurne le nœud avec la plus petite valeur f selon la structure du min-heap(arbre binaire)
Node *heap_pop(MinHeap *heap) {
    if (heap->size == 0) return NULL;
    
    Node *min_node = heap->nodes[0];
    heap->nodes[0] = heap->nodes[--heap->size];
    
    int i = 0;
    while (2 * i + 1 < heap->size) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;
        
        if (left < heap->size && heap->nodes[left]->f < heap->nodes[smallest]->f)
            smallest = left;
        
        if (right < heap->size && heap->nodes[right]->f < heap->nodes[smallest]->f)
            smallest = right;
        
        if (smallest == i) break;
        
        Node *temp = heap->nodes[i];
        heap->nodes[i] = heap->nodes[smallest];
        heap->nodes[smallest] = temp;
        i = smallest;
    }
    
    return min_node;
}

// Trouver l'indice d'un nœud dans le tas
int heap_find_index(MinHeap *heap, coord position, int ticks) {
    // Utiliser une table de hachage temporaire pour stocker les indices
    static HashTable *indices = NULL;
    if (!indices) indices = create_hash_table();
    
    // Vider la table si elle devient trop grande (à ajuster selon vos besoins)
    if (indices->size > 1000) {
        free(indices->buckets);
        indices->buckets = calloc(HASH_SIZE, sizeof(Node*));
        indices->size = 0;
    }
    
    // Chercher l'indice
    Node *found = hash_find(indices, position, ticks);
    if (found) return found->g; // Utiliser g comme stockage d'indice
    
    // Si non trouvé, recherche linéaire et mémorise
    for (int i = 0; i < heap->size; i++) {
        if (heap->nodes[i]->position.x == position.x && 
            heap->nodes[i]->position.y == position.y && 
            heap->nodes[i]->ticks == ticks) {
            
            // Mémoriser cet indice pour usage futur
            Node *index_node = create_node(position, ticks, i, 0, 0, NULL);
            hash_add(indices, index_node);
            
            return i;
        }
    }
    return -1;  // Non trouvé
}

// Remonter un nœud dans le tas après mise à jour
void heap_sift_up(MinHeap *heap, int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (heap->nodes[index]->f >= heap->nodes[parent]->f) break;
        
        // Échanger le nœud avec son parent
        Node *temp = heap->nodes[index];
        heap->nodes[index] = heap->nodes[parent];
        heap->nodes[parent] = temp;
        index = parent;
    }
}

// Faire descendre un nœud dans le tas
void heap_sift_down(MinHeap *heap, int index) {
    int smallest = index;
    int left, right;
    
    while (1) {
        left = 2 * index + 1;
        right = 2 * index + 2;
        
        if (left < heap->size && heap->nodes[left]->f < heap->nodes[smallest]->f)
            smallest = left;
        
        if (right < heap->size && heap->nodes[right]->f < heap->nodes[smallest]->f)
            smallest = right;
        
        if (smallest == index)
            break;
            
        // Échanger les nœuds
        Node *temp = heap->nodes[index];
        heap->nodes[index] = heap->nodes[smallest];
        heap->nodes[smallest] = temp;
        
        index = smallest;
    }
}

// Reconstruction du chemin
int *reconstruct_path(Node *node, int *path_length) {
    int length = 0;
    Node *current = node;
    while (current && current->parent) {
        length++;
        current = current->parent;
    }
    
    int *path = malloc(length * sizeof(int));
    if (!path) exit(EXIT_FAILURE);
    
    current = node;
    for (int i = length - 1; i >= 0; i--) {
        path[i] = current->direction;
        current = current->parent;
    }
    
    *path_length = length;
    return path;
}

// A* optimisé avec table de hach et min-heap
int *find_path(map *gameMap, coord start, coord goal, int max_ticks, int *path_length) {
    // Créer un tracker pour tous les nœuds alloués
    NodeTracker *tracker = create_node_tracker(1000);
    
    MinHeap *openHeap = create_min_heap(100);
    HashTable *closedTable = create_hash_table();
    HashTable *openTable = create_hash_table();
    
    // Créer le nœud de départ et le suivre avec le tracker
    Node *startNode = create_node(start, 0, 0, heuristique(start, goal), -1, NULL);
    track_node(tracker, startNode);
    
    heap_push(openHeap, startNode);
    hash_add(openTable, startNode);
    
    Node *best_node = startNode;
    double min_distance = heuristique(start, goal);
    
    while (openHeap->size > 0) {
        Node *current = heap_pop(openHeap);
        
        // Objectif atteint
        if (current->position.x == goal.x && current->position.y == goal.y) {
            int *path = reconstruct_path(current, path_length);
            cleanup_memory_with_tracker(openHeap, closedTable, openTable, tracker);
            return path;
        }
        
        // Déjà exploré
        if (hash_find(closedTable, current->position, current->ticks))
            continue;
        
        // Suivi du meilleur nœud pour approximation
        double current_distance = heuristique(current->position, goal);
        if (current_distance < min_distance) {
            min_distance = current_distance;
            best_node = current;
        }
        
        hash_add(closedTable, current);
        
        if (current->ticks >= max_ticks)
            continue;
        
        // Explorer les 5 actions
        for (int action = -1; action < 4; action++) {
            int next_ticks = current->ticks + 1;
            
            if (is_valid_move(gameMap, current->position, action, next_ticks) ==1) {
                coord next_pos = current->position;
                switch (action) {
                    case NORD: next_pos.y++; break;
                    case EST:  next_pos.x++; break;
                    case SUD:  next_pos.y--; break;
                    case OUEST: next_pos.x--; break;
                    default: break; // ATTENDRE
                }
                if(gameMap->surfaces[(int)roundf(next_pos.y)] == RIVER || gameMap->surfaces[(int)roundf(next_pos.y)] == RAILS || gameMap->surfaces[(int)roundf(next_pos.y)] == ROAD) {
                    // Si on est sur une rivière ou des rails, on ne peut pas attendre
                    int safe = 1;
                    for(int j = -1; j < 5; j++) {
                        
                        if (is_valid_move(gameMap, current->position, action, next_ticks+j) !=1) {
                            safe = 0;
                            break;
                        }
                    }
                    if (!safe) {
                        continue;
                    }
                }
                
                double next_g = current->g + 0.5;
                if (action != ATTENDRE) {
                    next_g += 0.5;
                }
                
                Node *closed_node = hash_find(closedTable, next_pos, next_ticks);
                if (closed_node && next_g >= closed_node->g)
                    continue;
                
        
                int update_existing = 0;
                Node *open_node = hash_find(openTable, next_pos, next_ticks);
                if (open_node) {
                    if (next_g < open_node->g) {
                        // Sauvegarder l'ancienne valeur f pour comparaison
                        double old_f = open_node->f;
                        
                        // Mettre à jour le nœud avec un meilleur coût
                        open_node->g = next_g;
                        open_node->f = next_g + open_node->h;
                        open_node->parent = current;
                        open_node->direction = action;
                        
                        // Utiliser la nouvelle fonction de mise à jour du tas
                        heap_update(openHeap, next_pos, next_ticks, open_node->f);
                    }
                    update_existing = 1;
                }
                
                if (!update_existing) {
                    Node *next_node = create_node(next_pos, next_ticks, next_g, 
                                                 heuristique(next_pos, goal), action, current);
                    track_node(tracker, next_node);
                    heap_push(openHeap, next_node);
                    hash_add(openTable, next_node);
                }
            }
        }
    }
    
    // Approximation si pas de chemin direct
    if (best_node != startNode) {
        // Vérifier que ce meilleur nœud permet des mouvements futurs
        int has_valid_moves = 0;
        for (int a = -1; a < 4; a++) {
            if (is_valid_move(gameMap, best_node->position, a, best_node->ticks + 1) == 1) {
                has_valid_moves = 1;
                break;
            }
        }
        
        if (has_valid_moves) {
            int *path = reconstruct_path(best_node, path_length);
            cleanup_memory_with_tracker(openHeap, closedTable, openTable, tracker);
            return path;
        }
    }
    
    *path_length = 0;
    cleanup_memory_with_tracker(openHeap, closedTable, openTable, tracker);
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

// Crée un tracker pour suivre tous les nœuds alloués
NodeTracker* create_node_tracker(int initial_capacity) {
    NodeTracker *tracker = malloc(sizeof(NodeTracker));
    if (!tracker) exit(EXIT_FAILURE);
    
    tracker->nodes = malloc(initial_capacity * sizeof(Node*));
    if (!tracker->nodes) {
        free(tracker);
        exit(EXIT_FAILURE);
    }
    
    tracker->capacity = initial_capacity;
    tracker->count = 0;
    return tracker;
}

// Ajoute un nœud au tracker
void track_node(NodeTracker *tracker, Node *node) {
    if (tracker->count >= tracker->capacity) {
        tracker->capacity *= 2;
        tracker->nodes = realloc(tracker->nodes, tracker->capacity * sizeof(Node*));
        if (!tracker->nodes) exit(EXIT_FAILURE);
    }
    
    tracker->nodes[tracker->count++] = node;
}

// Nouvelle fonction de nettoyage qui utilise le tracker
void cleanup_memory_with_tracker(MinHeap *heap, HashTable *closed, HashTable *open, NodeTracker *tracker) {
    // 1. Libérer les structures de données (mais pas les nœuds)
    free(heap->nodes);
    free(heap);
    
    free(closed->buckets);
    free(closed);
    
    free(open->buckets);
    free(open);
    
    // 2. Libérer tous les nœuds en une seule fois via le tracker
    for (int i = 0; i < tracker->count; i++) {
        free(tracker->nodes[i]);
    }
    
    // 3. Libérer le tracker lui-même
    free(tracker->nodes);
    free(tracker);
}

// Fonction pour mettre à jour un nœud dans le tas
void heap_update(MinHeap *heap, coord position, int ticks, double new_f) {
    // Simple recherche linéaire (moins efficace mais plus fiable)
    for (int i = 0; i < heap->size; i++) {
        if (heap->nodes[i]->position.x == position.x && 
            heap->nodes[i]->position.y == position.y && 
            heap->nodes[i]->ticks == ticks) {
            
            double old_f = heap->nodes[i]->f;
            heap->nodes[i]->f = new_f;
            
            if (new_f < old_f) {
                heap_sift_up(heap, i);
            } else {
                heap_sift_down(heap, i);
            }
            
            break;
        }
    }
}

