#ifndef REGLES_H
#define REGLES_H

#include <stdbool.h>
#include "conventions.h"
#include "map.h"

// Convertit une coordonnée locale (relative à un chunk) en coordonnée globale (relative à la map entière).
coord get_global_coordinate(coord co, map *gameMap);

// Convertit une coordonnée globale (relative à la map entière) en coordonnée locale (relative à un chunk).
coord get_local_coordinate(coord co, map *gameMap);

// Vérifie si une coordonnée donnée sur la map est mortelle (par exemple, un obstacle dangereux).
int is_deadly(map *gameMap, coord co, int ticks);

// Vérifie si une coordonnée donnée sur la map est bloquée (par exemple, un obstacle infranchissable).
int is_blocked(map *gameMap, coord co, int ticks);

// Vérifie si une coordonnée donnée est valide (par exemple, dans les limites de la map).
int is_valid(map *gameMap, coord co, int ticks);

// Vérifie si un mouvement dans une direction donnée est valide à partir d'une coordonnée donnée.
int is_valid_move(map *gameMap, coord co, int direction, int ticks);

// Déplace le joueur selon la direction et met à jour la map.
int play(map *gameMap, int direction, int *rollLink);

#endif // REGLES_H