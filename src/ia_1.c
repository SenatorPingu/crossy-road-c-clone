#include "ia_1.h"
#include <stdlib.h>
#include <stdio.h>

// Fonction heuristique pour A* (distance de Manhattan)
double heuristique(coord a, coord b) {
    return (double)(abs(a.x - b.x) + abs(a.y - b.y));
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

HashTable *create_hash_table() {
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
    MinHeap *openHeap = create_min_heap(100);
    HashTable *closedTable = create_hash_table();
    HashTable *openTable = create_hash_table();
    
    Node *startNode = create_node(start, 0, 0, heuristique(start, goal), -1, NULL);
    heap_push(openHeap, startNode);
    hash_add(openTable, startNode);
    
    Node *best_node = startNode;
    double min_distance = heuristique(start, goal);
    
    while (openHeap->size > 0) {
        Node *current = heap_pop(openHeap);
        
        // Objectif atteint
        if (current->position.x == goal.x && current->position.y == goal.y) {
            int *path = reconstruct_path(current, path_length);
            cleanup_memory(openHeap, closedTable, openTable);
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
            coord next_pos = current->position;
            int next_ticks = current->ticks + 1;
            
            switch (action) {
                case NORD: next_pos.y++; break;
                case EST:  next_pos.x++; break;
                case SUD:  next_pos.y--; break;
                case OUEST: next_pos.x--; break;
                default: break; // ATTENDRE
            }
            
            if (is_valid(gameMap, next_pos, next_ticks) == 1 && 
                is_valid(gameMap, next_pos, next_ticks + 1) == 1 && 
                is_valid(gameMap, next_pos, next_ticks - 1) == 1) {
                
                double next_g = current->g;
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
                        open_node->g = next_g;
                        open_node->f = next_g + open_node->h;
                        open_node->parent = current;
                        open_node->direction = action;
                    }
                    update_existing = 1;
                }
                
                if (!update_existing) {
                    Node *next_node = create_node(next_pos, next_ticks, next_g, heuristique(next_pos, goal), action, current);
                    heap_push(openHeap, next_node);
                    hash_add(openTable, next_node);
                }
            }
        }
    }
    
    // Approximation si pas de chemin direct
    if (best_node != startNode) {
        int *path = reconstruct_path(best_node, path_length);
        cleanup_memory(openHeap, closedTable, openTable);
        return path;
    }
    
    *path_length = 0;
    cleanup_memory(openHeap, closedTable, openTable);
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

void cleanup_memory(MinHeap *heap, HashTable *closed, HashTable *open) {
    // 1. Libérer la structure heap
    free(heap->nodes);
    free(heap);
    
    // 2. Libérer les nœuds dans la table closed
    for (int i = 0; i < HASH_SIZE; i++) {
        Node *current = closed->buckets[i];
        while (current) {
            Node *temp = current;
            current = current->next;
            free(temp);
        }
    }
    free(closed->buckets);
    free(closed);
    
    // 3. Libérer les nœuds dans la table open
    for (int i = 0; i < HASH_SIZE; i++) {
        Node *current = open->buckets[i];
        while (current) {
            Node *temp = current;
            current = current->next;
            free(temp);
        }
    }
    free(open->buckets);
    free(open);
}

int main()
{
   
    // Création de la map
    map *m = init_map();
    int game_over = 0;
    int score = 0;
    int ticks_max = 200;
    int path_index = 0;
    int *path = NULL;
    int path_length = 0;

    // Boucle principale du jeu
    while (!game_over)
    {
        // Déplacement automatique des objets à chaque tick
        float time = get_time();
        move_objects(m, score,time-TICKS);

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
