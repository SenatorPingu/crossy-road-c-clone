#include "threading.h"
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>

// Initialiser les données de planification
PlanningData* init_planning_data(map *gameMap, coord goal, int ticks_max) {
    PlanningData *data = malloc(sizeof(PlanningData));
    if (!data) {
        fprintf(stderr, "Échec d'allocation mémoire pour les données de planification\n");
        exit(EXIT_FAILURE);
    }
    
    data->gameMap = gameMap;
    data->current_pos = gameMap->player;
    data->predicted_next_pos = gameMap->player;
    data->goal = goal;
    data->ticks_max = ticks_max;
    data->path = NULL;
    data->path_length = 0;
    data->path_ready = 0;
    data->terminate = 0;
    data->animation_in_progress = 0;
    data->future_tick_offset = 0;
    
    pthread_mutex_init(&data->map_mutex, NULL);
    pthread_mutex_init(&data->path_mutex, NULL);
    
    return data;
}

// Nettoyer les données de planification
void cleanup_planning_data(PlanningData *data) {
    pthread_mutex_destroy(&data->map_mutex);
    pthread_mutex_destroy(&data->path_mutex);
    
    pthread_mutex_lock(&data->path_mutex);
    if (data->path != NULL) {
        free(data->path);
        data->path = NULL;
    }
    pthread_mutex_unlock(&data->path_mutex);
    
    free(data);
}

// Fonction exécutée par le thread de planification
void *planning_thread(void *arg) {
    PlanningData *data = (PlanningData*)arg;
    map *local_map = NULL;
    int iteration_count = 0;
    
    while (!data->terminate) {
        // Créer une copie locale de la map pour la planification
        pthread_mutex_lock(&data->map_mutex);
        local_map = deep_copy_map(data->gameMap);
        
        // Déterminer la position de départ
        coord start;
        int ticks_to_simulate;
        
        if (data->animation_in_progress) {
            // Pendant l'animation, utiliser la position prédite
            start = data->predicted_next_pos;
            // Simuler jusqu'à la fin de l'animation + le reste du chemin
            ticks_to_simulate = 1 + data->future_tick_offset;
        } else {
            // Sinon utiliser la position actuelle
            start = data->current_pos;
            // Simuler juste le nombre de ticks pour le chemin restant
            ticks_to_simulate = data->future_tick_offset;
        }
        
        coord goal = data->goal;
        int ticks_max = data->ticks_max;
        int animation_active = data->animation_in_progress;
        
        pthread_mutex_unlock(&data->map_mutex);
        
        // Calcul intensif pendant l'animation ou périodiquement
        if (animation_active || iteration_count % 5 == 0) {
            // Simuler les mouvements des objets pour le nombre de ticks calculé
            for (int i = 0; i < ticks_to_simulate; i++) {
                int time = get_time();
                move_objects(local_map, 0, time - TICKS);
            }
            
            // Calculer un nouveau chemin à partir de la position de départ
            int new_path_length = 0;
            int *new_path = find_path(local_map, start, goal, ticks_max, &new_path_length);
            
            // Mettre à jour le chemin partagé si un nouveau chemin a été trouvé
            if (new_path != NULL && new_path_length > 0) {
                pthread_mutex_lock(&data->path_mutex);
                
                // Libérer l'ancien chemin s'il existe
                if (data->path != NULL) {
                    free(data->path);
                }
                
                // Mettre à jour avec le nouveau chemin
                data->path = new_path;
                data->path_length = new_path_length;
                data->path_ready = 1;
                
                pthread_mutex_unlock(&data->path_mutex);
                
            } else {
                // Libérer la mémoire si aucun chemin n'a été trouvé
                if (new_path != NULL) {
                    free(new_path);
                }
            }
        }
        
        // Libérer la copie de la map
        free_deep_copy(local_map);
        
        // Attente adaptative: plus courte pendant animation, plus longue sinon
        if (animation_active) {
            usleep(1000); // 1ms - calcul intensif pendant l'animation
        } else {
            usleep(10000); // 10ms - économiser CPU quand pas d'animation
        }
        
        iteration_count++;
    }
    
    printf("[Thread] Planification terminée\n");
    return NULL;
}
//implementer par LOUIS
map *deep_copy_map(map *original) {
    map *copy = malloc(sizeof(map));
    return copy;
}

// implementer par LOUIS
void free_deep_copy(map *copy) {
   
}