#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "conventions.h"
#include "map.h"

coord get_global_coordinate(coord co, map *gameMap)
{
    coord globalCoord;
    globalCoord.x = co.x;
    globalCoord.y = co.y + gameMap->player.y;
    return globalCoord;
}

coord get_local_coordinate(coord co, map *gameMap)
{
    coord localCoord;
    localCoord.x = co.x;
    localCoord.y = co.y - gameMap->player.y;
    return localCoord;
}

bool is_deadly(map *gameMap, coord co)
{
    if (co.x < 0 || co.x >= WIDTH || co.y < 0 || co.y >= LENGTH)
        return false;
    if (gameMap->surfaces[co.y * WIDTH + co.x] == RIVER) // Exemple : RIVER est mortel
        return true;
    return false;
}

bool is_blocked(map *gameMap, coord co)
{
    if (co.x < 0 || co.x >= WIDTH || co.y < 0 || co.y >= LENGTH)
        return false;
    if (gameMap->surfaces[co.y * WIDTH + co.x] == ROAD) // Exemple : ROAD est bloqué
        return true;
    return false;
}

bool is_valid(map *gameMap, coord co)
{
    if (co.x < 0 || co.x >= WIDTH || co.y < 0 || co.y >= LENGTH)
        return false;
    if (is_deadly(gameMap, co) || is_blocked(gameMap, co))
        return false;
    return true;
}

bool is_valid_move(map *gameMap, coord co, int direction)
{
    switch (direction)
    {
    case NORD:
        co.y--;
        break;
    case EST:
        co.x++;
        break;
    case SUD:
        co.y++;
        break;
    case OUEST:
        co.x--;
        break;
    default:
        return false;
    }
    return is_valid(gameMap, co);
}

/* bool is_valid_in_future(map *gameMap, coord co)
{
    // Implémentation future basée sur la logique du jeu
    return true;
} */

int main()
{
    map *gameMap = init_map(); // Utilisation de la fonction init_map() définie dans map.h

    // Exemple d'utilisation des fonctions
    coord playerPos = gameMap->player;
    coord newPos = {playerPos.x, playerPos.y + 1};

    if (is_valid_move(gameMap, newPos, SUD))
    {
        printf("Le mouvement est valide.\n");
    }
    else
    {
        printf("Le mouvement est invalide.\n");
    }

    free_map(gameMap); // Libération de la mémoire
    return 0;
}
