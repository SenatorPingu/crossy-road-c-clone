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
        if (gameMap->objects[co.y]->objects[gameMap->objects[co.y]->velocity * ticks + co.x] != 0)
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
        if (gameMap->objects[co.y]->objects[gameMap->objects[co.y]->velocity * ticks + co.x] != 0)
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
    // Calculer la nouvelle position potentielle du joueur
    coord next = gameMap->player;
    switch (direction) {
        case NORD:  next.y--; break;
        case SUD:   next.y++; break;
        case EST:   next.x++; break;
        case OUEST: next.x--; break;
        default: return 0;
    }
    // Vérifier les limites de la map
    if (next.x < 0 || next.x >= WIDTH || next.y < 0 || next.y >= LENGTH)
        return -1; // Mort ou mouvement impossible

    // Vérifier si la case est mortelle (obstacle, eau, etc.)
    if (is_deadly(gameMap, next, 0))
        return -1; // Mort

    // Vérifier si la case est bloquée (arbre, mur, etc.)
    if (is_blocked(gameMap, next, 0))
        return 0; // Mouvement impossible

    // Score provisoire (pour le test)
    int score = get_global_coordinate(next, gameMap).y * WIDTH + get_global_coordinate(next, gameMap).y;

    // Si le joueur avance vers le haut (NORD) et atteint le haut de l'écran, on fait défiler la map
    if (direction == NORD && next.y == 0) {
        one_roll(gameMap, score);
        // Le joueur reste sur la même ligne visuelle
        // (il ne descend pas, la map défile)
    } else {
        // Déplacement normal
        gameMap->player = next;
    }
    return 1; // Mouvement réussi
}