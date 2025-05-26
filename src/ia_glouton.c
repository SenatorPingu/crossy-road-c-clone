#include "ia_glouton.h"
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// Fonction utilitaire pour rechercher des powerups à proximité
coord find_nearest_powerup(map *gameMap, coord pos, int search_radius) {
    coord target = {-1, -1}; // Coordonnées invalides si aucun powerup n'est trouvé
    float min_distance = 999999.0;
    
    // Recherche dans un rayon autour du joueur
    for (int y = pos.y - search_radius; y <= pos.y + search_radius; y++) {
        // Vérification que l'indice est dans les limites
        if (y < 0 || y >= LENGTH) continue;
        
        data *powerups = gameMap->chunks[(int)y]->powerups;
        if (powerups && powerups->size > 0) {
            for (int i = 0; i < powerups->size; i++) {
                // Si le powerup existe et n'a pas été ramassé
                if (powerups->types[i] != 0) {
                    float powerup_x = powerups->positions[i];
                    float dist = (powerup_x - pos.x) * (powerup_x - pos.x) + (y - pos.y) * (y - pos.y);
                    
                    if (dist < min_distance) {
                        min_distance = dist;
                        target.x = powerup_x;
                        target.y = y;
                    }
                }
            }
        }
    }
    
    return target;
}

// Fonction utilitaire pour vérifier si on est sur une rivière
int is_river_surface(map *gameMap, int y) {
    if (y < 0 || y >= LENGTH) return 0;
    return gameMap->surfaces[y] == RIVER;
}

// Fonction pour évaluer si une position sur une rivière a des plateformes sûres
int has_safe_platform(map *gameMap, coord pos, int tick) {
    if (!is_river_surface(gameMap, (int)pos.y)) return 1; // Pas une rivière, pas de contrainte spéciale
    
    chunk *c = gameMap->chunks[(int)pos.y];
    if (!c || !c->objects) return 0; // Pas d'objets = noyade dans la rivière
    
    // Vérifier s'il y a un objet (plateforme) à cette position au tick donné
    for (int i = 0; i < c->objects->size; i++) {
        float obj_x = c->objects->positions[i] + c->velocity * tick * TICKS;
        int obj_type = c->objects->types[i];
        int len = len_movable(obj_type);
        
        // Vérifier si le joueur peut se tenir sur cet objet
        if (pos.x >= obj_x && pos.x < obj_x + len) {
            return 1; // Il y a une plateforme sûre
        }
    }
    
    return 0; // Pas de plateforme = danger
}

// Évalue la sécurité d'une direction en regardant plusieurs ticks dans le futur
int evaluate_safety(map *gameMap, coord pos, int direction, int lookahead_ticks) {
    coord next_pos = pos;
    
    // Obtenir la position suivante en fonction de la direction
    switch (direction) {
        case NORD: next_pos.y++; break;
        case SUD:  next_pos.y--; break;
        case EST:  next_pos.x++; break;
        case OUEST: next_pos.x--; break;
        default: break; // ATTENDRE garde la même position
    }
    
    // Vérifie si le mouvement immédiat est valide
    int initial_check = is_valid_move(gameMap, pos, direction, 0);
    if (initial_check != 1) {
        return -100; // Position immédiatement dangereuse ou invalide
    }
    
    // Bonus spécial pour entrer sur une rivière avec une plateforme
    int safety_score = 0;
    if (is_river_surface(gameMap, next_pos.y) && has_safe_platform(gameMap, next_pos, 0)) {
        safety_score += 15; // Bonus pour aller sur une plateforme sûre
    }
    
    // Vérifier la sécurité future
    for (int tick = 1; tick <= lookahead_ticks; tick++) {
        // Pour les rivières, vérifier spécifiquement les plateformes
        if (is_river_surface(gameMap, next_pos.y)) {
            if (has_safe_platform(gameMap, next_pos, tick)) {
                safety_score += 2; // Bonus pour rester sur une plateforme
            } else {
                safety_score -= (lookahead_ticks - tick + 1) * 25; // Pénalité forte pour noyade
            }
        } else {
            // Vérification standard pour les autres surfaces
            int future_status = is_valid(gameMap, next_pos, tick);
            
            if (future_status == 0) { // deadly
                safety_score -= (lookahead_ticks - tick + 1) * 20; // Pénalité plus forte si danger imminent
            } else if (future_status == 2) { // blocked
                safety_score -= 5; // Pénalité modérée
            } else {
                safety_score += 1; // Petit bonus pour chaque tick de sécurité
            }
        }
    }
    
    return safety_score;
}

// IA gloutonne améliorée avec recherche de powerups et évaluation de sécurité
int get_greedy_move(map *gameMap) {
    static int last_random_move = -1;
    static int consecutive_same_moves = 0;
    
    coord pos = gameMap->player;
    int best_direction = ATTENDRE;
    int best_score = -99999;
    
    // Recherche un powerup proche
    coord powerup = find_nearest_powerup(gameMap, pos, 5); // Cherche dans un rayon de 5 cases
    
    // Tous les mouvements possibles
    int directions[5] = {NORD, EST, OUEST, SUD, ATTENDRE};
    
    // Initialise le générateur de nombres aléatoires si ce n'est pas déjà fait
    static int rng_initialized = 0;
    if (!rng_initialized) {
        srand(time(NULL));
        rng_initialized = 1;
    }
    
    // Score de base pour chaque direction
    int base_scores[5] = {50, 20, 20, 0, 5}; // NORD, EST, OUEST, SUD, ATTENDRE
    
    for (int i = 0; i < 5; i++) {
        int direction = directions[i];
        
        // Vérifier si le mouvement est valide
        if (is_valid_move(gameMap, pos, direction, 0) != 1) {
            continue; // Ignorer les mouvements non valides
        }
        
        int score = base_scores[i];
        
        // Bonus pour aller vers un powerup
        if (powerup.x >= 0 && powerup.y >= 0) {
            coord next_pos = pos;
            switch (direction) {
                case NORD: next_pos.y++; break;
                case SUD:  next_pos.y--; break;
                case EST:  next_pos.x++; break;
                case OUEST: next_pos.x--; break;
                default: break;
            }
            
            // Calcule la distance actuelle et la nouvelle distance vers le powerup
            float current_dist = (powerup.x - pos.x) * (powerup.x - pos.x) + 
                                 (powerup.y - pos.y) * (powerup.y - pos.y);
            float new_dist = (powerup.x - next_pos.x) * (powerup.x - next_pos.x) + 
                             (powerup.y - next_pos.y) * (powerup.y - next_pos.y);
            
            // Bonus si on se rapproche du powerup
            if (new_dist < current_dist) {
                score += 30;
            }
        }
        
        // Ajouter l'évaluation de sécurité
        score += evaluate_safety(gameMap, pos, direction, 3); // Regarde 3 ticks dans le futur
        
        // Pénalité pour rester à la même position
        if (direction == ATTENDRE) {
            if (gameMap->surfaces[(int)pos.y] == RIVER) {
                score -= 30; // Pénalité très forte sur la rivière
            } else if (gameMap->surfaces[(int)pos.y] == ROAD || 
                       gameMap->surfaces[(int)pos.y] == RAILS) {
                score -= 20; // Pénalité forte sur la route ou les rails
            }
        }
        
        // Petite composante aléatoire pour éviter les comportements répétitifs
        score += (rand() % 5);
        
        // Anti-blocage: éviter de répéter le même mouvement trop souvent
        if (direction == last_random_move && consecutive_same_moves > 2) {
            score -= consecutive_same_moves * 10;
        }
        
        // Conserver le meilleur mouvement
        if (score > best_score) {
            best_score = score;
            best_direction = direction;
        }
    }
    
    // Mise à jour du compteur de mouvements consécutifs
    if (best_direction == last_random_move) {
        consecutive_same_moves++;
    } else {
        consecutive_same_moves = 0;
        last_random_move = best_direction;
    }
    
    // Si aucun mouvement valide n'a été trouvé, attendre
    if (best_direction == -1) {
        return ATTENDRE;
    }
    
    return best_direction;
}
