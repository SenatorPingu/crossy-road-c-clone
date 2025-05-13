#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "conventions.h"
#include "map.h"

#define unknown -1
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
    if (co.y <= START.y - 3)
    {
        return deadly;
    }
    else if (co.x < (WIDTH - WIDTH_EXPLOITABLE) / 2 || co.x >= (WIDTH + WIDTH_EXPLOITABLE) / 2 || co.y < 0 || co.y >= LENGTH)
    {
        return blocked;
    }
    else
    {
        // On vérifie que la case en amont est libre pour la prediction
        int objectpos = co.x - gameMap->chunks[co.y]->velocity * ticks;
        if (objectpos < 0 || objectpos >= WIDTH)
        {
            return unknown;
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

coord *directions_to_coords(map *gameMap, int *directions, int len)
{
    coord *coords = malloc(len * sizeof(coord));
    if (coords == NULL)
    {
        fprintf(stderr, "Erreur d'allocation mémoire pour les coordonnées\n");
        return NULL;
    }
    coords[0] = gameMap->player;

    for (int i = 1; i < len; i++)
    {
        coords[i] = coords[i - 1];
        switch (directions[i])
        {
        case NORD:
            coords[i].y--;
            break;
        case SUD:
            coords[i].y++;
            break;
        case EST:
            coords[i].x++;
            break;
        case OUEST:
            coords[i].x--;
            break;
        default:
            free(coords);
            return NULL;
        }
    }
    return coords;
}

// On donne le chemin pour obtimiser le score espéré
int score(map *gameMap, coord *co, int len)
{
    int score = gameMap->score + co[len - 1].y - gameMap->player.y;
    for (int i = 0; i < len; i++)
    {
        score += gameMap->chunks[co[i].y]->powerups[co[i].x];
    }
    return score;
}

int play(map *gameMap, int direction)
{
    // Calculer la nouvelle position potentielle du joueur
    coord next = gameMap->player;
    switch (direction)
    {
    case NORD:
        next.y++;
        break;
    case SUD:
        next.y--;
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
    // Vérifier les limites de la zone exploitable (couloir central)
    if (next.x < (WIDTH - WIDTH_EXPLOITABLE) / 2 || next.x >= (WIDTH + WIDTH_EXPLOITABLE) / 2 || next.y < 0 || next.y >= LENGTH)
        return 0; // Mouvement impossible

    // Vérifier si la case est mortelle (obstacle, eau, etc.)
    if (is_valid(gameMap, next, 1) == deadly)
        return -1; // Mort

    // Vérifier si la case est bloquée (arbre, mur, etc.)
    if (is_valid(gameMap, next, 1) == blocked)
        return 0; // Mouvement impossible

    if (next.y == START.y - 3)
    {
        // si le joueur descend vers le bas (SUD) et atteint le bas de l'écran il meurt
        return -1; // Mort
    }

    // Si le joueur avance vers le haut (NORD) et atteint le haut de l'écran, on fait défiler la map
    if (direction == NORD && next.y > START.y)
    {
        one_roll(gameMap, gameMap->score);
    }
    else
    {
        // Déplacement normal
        gameMap->player = next;
        if (gameMap->chunks[next.y]->objects[next.x] != 0)
        {
            // Si le joueur est sur un powerup, on l'ajoute au score
            gameMap->score += gameMap->chunks[next.y]->powerups[next.x];
            gameMap->chunks[next.y]->powerups[next.x] = 0;
        }
    }
    return 1; // Mouvement réussi
}