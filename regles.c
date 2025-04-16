#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "conventions.h"
#include "map.h"

coord get_global_coordinate(coord co, map *gameMap)
{
    coord globalCoord;
    globalCoord.x = co.x;
    globalCoord.y = co.y + gameMap->offset_chunk;
    return globalCoord;
}

coord get_local_coordinate(coord co, map *gameMap)
{
    coord localCoord;
    localCoord.x = co.x;
    localCoord.y = co.y - gameMap->offset_chunk;
    return localCoord;
}

int is_deadly(map *gameMap, coord co, int ticks)
{
    if (co.x < 0 || co.x >= WIDTH || co.y < 0 || co.y >= LENGTH)
    {
        return 0;
    }
    else if (gameMap->objects[co.y]->velocity * ticks + co.x >= 0 && gameMap->objects[co.y]->velocity * ticks + co.x < WIDTH)
    {
        if (gameMap->objects[co.y]->objects[gameMap->objects[co.y]->velocity * ticks + co.x] == 0)
            return 1;
        else
            return 0;
    }
    else
    {
        return 2;
    }
    return 0;
}

int is_blocked(map *gameMap, coord co, int ticks)
{
    if (co.x < 0 || co.x >= WIDTH || co.y < 0 || co.y >= LENGTH)
    {
        return 0;
    }
    else if (gameMap->objects[co.y]->velocity * ticks + co.x >= 0 && gameMap->objects[co.y]->velocity * ticks + co.x < WIDTH)
    {
        if (gameMap->objects[co.y]->objects[gameMap->objects[co.y]->velocity * ticks + co.x] == 0)
            return 1;
        else
            return 0;
    }
    else
    {
        return 2;
    }
    return 0;
}

int is_valid(map *gameMap, coord co, int ticks)
{
    if (co.x < 0 || co.x >= WIDTH || co.y < 0 || co.y >= LENGTH)
        return 0;
    if (is_deadly(gameMap, co, ticks) || is_blocked(gameMap, co, ticks))
        return 0;
    return 1;
}

int is_valid_move(map *gameMap, coord co, int direction, int ticks)
{
    switch (direction)
    {
    case NORD:
        co.y++;
        break;
    case EST:
        co.x++;
        break;
    case SUD:
        co.y--;
        break;
    case OUEST:
        co.x--;
        break;
    default:
        return false;
    }
    return is_valid(gameMap, co, ticks);
}

int play(map *gameMap, int direction)
{
    if (!is_valid_move(gameMap, gameMap->player, direction, 0)) // TODO: mort à gérer
        return 0;

    coord co = gameMap->player;

    switch (direction)
    {
    case NORD:
        if (co.y < START.y)
        {
            co.y++;
        }
        else
        {
            one_roll(gameMap);
            gameMap->offset_chunk++;
        }
        break;
    case EST:
        co.x++;
        break;
    case SUD:
        co.y--;
        break;
    case OUEST:
        co.x--;
        break;
    default:
        return false;
    }
    return false;
}

int main()
{
    map *gameMap = init_map(); // Utilisation de la fonction init_map() définie dans map.h

    // Exemple d'utilisation des fonctions
    coord playerPos = gameMap->player;
    coord newPos = {playerPos.x, playerPos.y + 1};

    if (is_valid_move(gameMap, newPos, SUD, 0))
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
