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
        return unknown;
    }
    else
    {
        int found_object = 0;
        float offset = gameMap->chunks[(int)roundf(co.y)]->velocity * ticks;
        if (gameMap->chunks[(int)roundf(co.y)]->objects && gameMap->chunks[(int)roundf(co.y)]->objects->size > 0)
        {
            for (int i = 0; i < gameMap->chunks[(int)roundf(co.y)]->objects->size; i++)
            {
                if ((int)roundf((gameMap->chunks[(int)roundf(co.y)]->objects->positions[i]) + offset) == roundf(co.x) && gameMap->chunks[(int)roundf(co.y)]->objects->types[i] != 0)
                {
                    found_object = 1;
                    break;
                }
            }
        }
        if (gameMap->surfaces[(int)roundf(co.y)] == RIVER)
        {
            if (!found_object)
            {
                return deadly;
            }
            else
            {
                return pass;
            }
        }
        else if (gameMap->surfaces[(int)roundf(co.y)] == ROAD)
        {
            if (found_object)
            {
                return deadly;
            }
            else
            {
                return pass;
            }
        }
        else if (gameMap->surfaces[(int)roundf(co.y)] == LAWN)
        {
            if (found_object)
            {
                return blocked;
            }
            else
            {
                return pass;
            }
        }
        else if (gameMap->surfaces[(int)roundf(co.y)] == RAILS)
        {
            if (found_object)
            {
                return deadly;
            }
            else
            {
                return pass;
            }
        }
        else
        {
            return unknown;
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
    int maxy = gameMap->player.y;
    for (int i = 0; i < len; i++)
    {
        if ((int)roundf(co[i].y) > maxy)
        {
            maxy = (int)roundf(co[i].y);
        }
    }
    int score = gameMap->score + maxy - gameMap->player.y;
    for (int i = 0; i < len; i++)
    {
        // Recherche d'un powerup à la position (co[i].x, co[i].y)
        int powerup_value = 0;
        data *powerups = gameMap->chunks[(int)co[i].y]->powerups;
        if (powerups && powerups->size > 0)
        {
            for (int j = 0; j < powerups->size; j++)
            {
                if ((int)roundf(powerups->positions[j]) == (int)roundf(co[i].x) && powerups->types[j] != 0)
                {
                    powerup_value = powerups->types[j];
                    break;
                }
            }
        }
        score += powerup_value;
    }
    return score;
}

int play(map *gameMap, int direction, int *rollLink)
{
    // Calculer la nouvelle position potentielle du joueur
    coord next = gameMap->player;
    switch (direction)
    {
    case NORD:
        next.y += 1;
        break;
    case SUD:
        next.y -= 1;
        break;
    case EST:
        next.x += 1;
        break;
    case OUEST:
        next.x -= 1;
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
        *rollLink = 1;
    }
    else
    {
        // Déplacement normal
        gameMap->player = next;
        // Gestion des powerups (nouvelle structure)
        int found_powerup = 0;
        int powerup_index = -1;
        data *powerups = gameMap->chunks[(int)next.y]->powerups;
        if (powerups && powerups->size > 0)
        {
            for (int i = 0; i < powerups->size; i++)
            {
                if ((int)(powerups->positions[i]) == (int)next.x && powerups->types[i] != 0)
                {
                    found_powerup = 1;
                    powerup_index = i;
                    break;
                }
            }
        }
        if (found_powerup)
        {
            gameMap->score += powerups->types[powerup_index];
            powerups->types[powerup_index] = 0;
        }
    }

    return 1; // Mouvement réussi
}