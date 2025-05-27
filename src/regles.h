#ifndef REGLES_H
#define REGLES_H

#include <stdbool.h>
#include "conventions.h"
#include "map.h"

// Convertit une coordonnée locale (relative à un chunk) en coordonnée globale (relative à la map entière).
coord get_global_coordinate(coord co, map *gameMap);

// Convertit une coordonnée globale (relative à la map entière) en coordonnée locale (relative à un chunk).
coord get_local_coordinate(coord co, map *gameMap);

// Vérifie si une coordonnée donnée est valide (par exemple, dans les limites de la map).
int is_valid(map *gameMap, coord co, int ticks);

// Vérifie si un mouvement dans une direction donnée est valide à partir d'une coordonnée donnée.
int is_valid_move(map *gameMap, coord co, int direction, int ticks);

// Convertit un tableau de directions en coordonnées correspondantes
coord *directions_to_coords(map *gameMap, coord* start, int *directions, int len);

// Calcule le score espéré pour un chemin donné
int score(map *gameMap, coord *co, int len);

// Déplace le joueur selon la direction et met à jour la map.
int play(map *gameMap, int direction, int *rollLink);

// Correction de la position
coord correct_position(coord co, map *gameMap);

#endif // REGLES_H