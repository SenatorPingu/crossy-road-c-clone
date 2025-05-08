#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "conventions.h"
#include "map.h"

#define uknown -1
#define deadly 0
#define pass 1
#define blocked 2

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

int is_valid(map *gameMap, coord co, int ticks)
{
    if (co.x < 0 || co.x >= WIDTH || co.y < 0 || co.y >= LENGTH)
    {
        return blocked;
    }
    else
    {
        // On vérifie que la case en amont est libre pour la prediction
        int objectpos = co.x - gameMap->chunks[co.y]->velocity * ticks;
        if (objectpos < 0 || objectpos >= WIDTH)
        {
            return uknown;
        }
        else if (gameMap->surfaces[co.y] == RIVER)
        {
            if (gameMap->chunks[co.y]->objects[objectpos] == 0)
            {
                return deadly;
            }
            else
            {
                return pass;
            }
        }
        else if (gameMap->surfaces[co.y] == ROAD)
        {
            if (gameMap->chunks[co.y]->objects[objectpos] != 0)
            {
                return deadly;
            }
            else
            {
                return pass;
            }
        }
        else if (gameMap->surfaces[co.y] == LAWN)
        {
            if (gameMap->chunks[co.y]->objects[objectpos] != 0)
            {
                return blocked;
            }
            else
            {
                return pass;
            }
        }
        else if (gameMap->surfaces[co.y] == RAILS)
        {
            if (gameMap->chunks[co.y]->objects[objectpos] != 0)
            {
                return deadly;
            }
            else
            {
                return pass;
            }
        }
    }
    return pass;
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
    // Calculer la nouvelle position potentielle du joueur
    coord next = gameMap->player;
    switch (direction)
    {
    case NORD:
        next.y--;
        break;
    case SUD:
        next.y++;
        break;
    case EST:
        next.x++;
        break;
    case OUEST:
        next.x--;
        break;
    default:
        return 0;
    }
    // Vérifier les limites de la map
    if (next.x < 0 || next.x >= WIDTH || next.y < 0 || next.y >= LENGTH)
        return -1; // Mort ou mouvement impossible

    // Vérifier si la case est mortelle (obstacle, eau, etc.)
    if (is_valid(gameMap, next, 0) == deadly)
        return -1; // Mort

    // Vérifier si la case est bloquée (arbre, mur, etc.)
    if (is_valid(gameMap, next, 0) == blocked)
        return 0; // Mouvement impossible

    // Score provisoire (pour le test)
    int score = get_global_coordinate(next, gameMap).y * WIDTH + get_global_coordinate(next, gameMap).y;

    // Si le joueur avance vers le haut (NORD) et atteint le haut de l'écran, on fait défiler la map
    if (direction == NORD && next.y == 0)
    {
        one_roll(gameMap, score);
        // Le joueur reste sur la même ligne visuelle
        // (il ne descend pas, la map défile)
    }
    else
    {
        // Déplacement normal
        gameMap->player = next;
    }
    return 1; // Mouvement réussi
}