#ifndef THREADING_H
#define THREADING_H

#include <pthread.h>
#include "regles.h"
#include "ia_1.h"  // Pour les fonctions A*

// Structure pour partager les données entre les threads
typedef struct {
    // ---- Données du jeu et synchronisation ----
    map *gameMap;                 // Carte de jeu
    pthread_mutex_t map_mutex;    // Mutex pour protéger l'accès à la map
    int terminate;                // Signal pour arrêter le thread
    
    // ---- État actuel du joueur ----
    coord current_pos;            // Position actuelle du joueur
    coord predicted_next_pos;     // Position prévue après mouvement en cours
    int animation_in_progress;    // Indique si un mouvement est en cours d'animation
    int future_tick_offset;       // Nombre de mouvements restants dans le chemin actuel
    
    // ---- Objectif de planification ----
    coord goal;                   // Destination finale
    int ticks_max;                // Horizon maximal de planification
    
    // ---- Chemin calculé par le thread ----
    int *path;                    // Tableau des actions à effectuer
    int path_length;              // Nombre d'actions dans le chemin
    int path_ready;               // Indique qu'un nouveau chemin est disponible
    pthread_mutex_t path_mutex;   // Mutex pour protéger l'accès au chemin
} PlanningData;

// Fonctions de threading
PlanningData* init_planning_data(map *gameMap, coord goal, int ticks_max);
void cleanup_planning_data(PlanningData *data);
void* planning_thread(void *arg);
map* deep_copy_map(map *original);
void free_deep_copy(map *copy);

#endif
