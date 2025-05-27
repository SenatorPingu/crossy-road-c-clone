#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include "conventions.h"
#include "map.h"
#include "data_base.h"
#include "regles.h"

/**
 * @brief Constantes définissant les états possibles d'une case de la map
 */
#define unknown -1  /**< Type de surface inconnu ou non défini */
#define deadly 0    /**< Case mortelle (collision, noyade, etc.) */
#define pass 1      /**< Case traversable sans danger */
#define blocked 2   /**< Case bloquée par un obstacle fixe */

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
    // Vérification 1: Zone mortelle en bas de l'écran (limite inférieure)
    if (co.y <= START.y - 3)
    {
        return deadly;
    }
    // Vérification 2: Limites de la zone exploitable (couloir central)
    else if (co.x < (WIDTH - WIDTH_EXPLOITABLE) / 2 || co.x >= (WIDTH + WIDTH_EXPLOITABLE) / 2 || co.y < 0 || co.y >= LENGTH)
    {
        return blocked;
    }
    else
    {
        // Vérification 3: Détection des objets mobiles avec calcul de position future
        int found_object = 0;
        // Calcul de l'offset de déplacement des objets basé sur leur vitesse
        float offset = gameMap->chunks[(int)roundf(co.y)]->velocity / TICKS * ticks;
        if (gameMap->chunks[(int)roundf(co.y)]->objects && gameMap->chunks[(int)roundf(co.y)]->objects->size > 0)
        {
            for (int i = 0; i < gameMap->chunks[(int)roundf(co.y)]->objects->size; i++)
            {
                // Calculer la position de l'objet avec l'offset de vitesse
                float object_position = gameMap->chunks[(int)roundf(co.y)]->objects->positions[i] + offset;
                int object_type = gameMap->chunks[(int)roundf(co.y)]->objects->types[i];

                // Ignorer les objets de type 0 (vides)
                if (object_type == 0)
                {
                    continue;
                }

                // Obtenir la taille de l'objet
                int object_size = len_movable(object_type);

                // Hitbox de l'objet : de la position (bord gauche) à position + taille
                float start = object_position;
                float end = object_position + object_size;
                if (co.x >= start && co.x < end)
                {
                    // printf("Collision avec l'objet de type %d à la position %f (taille %d)\n", object_type, object_position, object_size);
                    found_object = 1;
                    break;
                }
            }
        }
        // Vérification 4: Analyse du comportement selon le type de surface
        if (gameMap->surfaces[(int)roundf(co.y)] == RIVER)
        {
            // RIVIÈRE: sans rondin = noyade, avec rondin = sécurisé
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
            // ROUTE: avec véhicule = collision mortelle, sans véhicule = passage libre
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
            // PELOUSE: avec arbre = bloqué, sans arbre = passage libre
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
            // RAILS: avec train = collision mortelle, sans train = passage libre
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

int is_valid_move(map *gameMap, coord current_pos, int direction, int ticks)
{
    coord next_pos = current_pos;

    switch (direction)
    {
    case NORD:
        next_pos.y++;
        break;
    case EST:
        next_pos.x++;
        break;
    case SUD:
        next_pos.y--;
        break;
    case OUEST:
        next_pos.x--;
        break;
    case ATTENDRE:
    {
        int status_at_current_pos = is_valid(gameMap, next_pos, ticks);
        if (status_at_current_pos == deadly)
        {
            return -1; // Mortel de rester à current_pos
        }
        else
        {
            // Si ce n'est pas mortel, il est considéré comme passable d'attendre
            return 1;
        }
    }
    default:
        return 0; // Direction invalide
    }
    // Vérifications des limites pour la next_pos calculée (pour les mouvements NORD, EST, SUD, OUEST)
    // Les constantes WIDTH, WIDTH_EXPLOITABLE, LENGTH sont attendues de conventions.h
    if (next_pos.x < (WIDTH - WIDTH_EXPLOITABLE) / 2 ||
        next_pos.x >= (WIDTH + WIDTH_EXPLOITABLE) / 2 ||
        next_pos.y < 0 ||
        next_pos.y >= LENGTH)
    {
        return 0; // Hors limites -> mouvement impossible
    }

    // Vérifier la nature de \'next_pos\' en utilisant is_valid
    int target_status = is_valid(gameMap, next_pos, ticks);

    if (target_status == deadly)
    {              // \'deadly\' est défini comme 0
        return -1; // Le mouvement mène à une case mortelle
    }
    else if (target_status == blocked)
    {             // \'blocked\' est défini comme 2
        return 0; // Le mouvement mène à une case bloquée
    }
    else if (target_status == pass)
    {             // \'pass\' est défini comme 1
        return 1; // Le mouvement est passable
    }
    else if (target_status == unknown)
    { // \'unknown\' est défini comme -1
        // Cohérent avec le comportement implicite de la fonction \'play\':
        // si ce n\'est pas mortel ou bloqué, c\'est traité comme passable.
        return 1;
    }
    return 0;
}

coord *directions_to_coords(map *gameMap, coord *start, int *directions, int len)
{
    // Allocation de mémoire pour le tableau de coordonnées résultant
    coord *coords = malloc(len * sizeof(coord));
    if (coords == NULL)
    {
        fprintf(stderr, "Erreur d'allocation mémoire pour les coordonnées\n");
        return NULL;
    }
    // La première coordonnée est la position de départ
    coords[0] = *start;

    // Simulation de chaque mouvement de la séquence
    for (int i = 1; i < len; i++)
    {
        // Gestion spéciale pour les rivières: déplacement automatique avec les rondins
        if (gameMap->chunks[(int)roundf(coords[i - 1].y)]->velocity != 0 && gameMap->surfaces[(int)roundf(coords[i - 1].y)] == RIVER)
        {
            // Décalage horizontal du joueur en fonction de la vitesse du rondin
            coords[i - 1].x += gameMap->chunks[(int)roundf(coords[i - 1].y)]->velocity / TICKS;
            coords[i - 1] = correct_position(coords[i - 1], gameMap);
        }

        // Application du mouvement selon la direction spécifiée
        coords[i] = coords[i - 1];
        switch (directions[i])
        {
        case NORD:
            coords[i].y++;
            break;
        case SUD:
            coords[i].y--;
            break;
        case EST:
            coords[i].x++;
            break;
        case OUEST:
            coords[i].x--;
            break;
        case ATTENDRE:
            break; // Pas de changement de position
        default:
            // Direction invalide, libérer la mémoire et retourner NULL
            free(coords);
            return NULL;
        }
        // Correction automatique de la position selon les règles du jeu
        coords[i] = correct_position(coords[i], gameMap);
    }
    return coords;
}

// Calcule le score espéré pour un chemin donné en optimisant la progression et les collectibles
int score(map *gameMap, coord *co, int len)
{
    // Étape 1: Trouver la coordonnée Y maximale atteinte dans le chemin
    int maxy = gameMap->player.y;
    for (int i = 0; i < len; i++)
    {
        if ((int)roundf(co[i].y) > maxy)
        {
            maxy = (int)roundf(co[i].y);
        }
    }
    // Étape 2: Calculer le score de progression (score actuel + distance parcourue)
    int score = gameMap->score + maxy - gameMap->player.y;
    
    // Étape 3: Ajouter les points bonus pour chaque powerup collecté sur le chemin
    for (int i = 0; i < len; i++)
    {
        // Gestion des powerups (nouvelle structure)
        int found_powerup = 0;
        int powerup_index = -1;
        data *powerups = gameMap->chunks[(int)roundf(co[i].y)]->powerups;
        if (powerups && powerups->size > 0)
        {
            for (int j = 0; j < powerups->size; j++)
            {
                // Vérification si le joueur passe sur un powerup (zone de 1x1 centrée sur la position)
                if (powerups->positions[j] - 0.5 <= co[i].x && powerups->positions[j] + 0.5 >= co[i].x && powerups->types[j] != 0)
                {
                    found_powerup = 1;
                    powerup_index = j;
                    break;
                }
            }
        }
        if (found_powerup)
        {
            score += 1; // Bonus de +1 point par powerup collecté
        }
    }
    return score;
}

coord correct_position(coord co, map *gameMap)
{
    // Si la surface n'est pas RIVER, on arrondit les coordonnées du joueur
    if (gameMap->chunks[(int)roundf(co.y)]->velocity == 0 || gameMap->surfaces[(int)roundf(co.y)] != RIVER)
    {
        co.x = (int)roundf(co.x);
        co.y = (int)roundf(co.y);
    }

    // Si c'est un rondin, on aimante la position du joueur sur le rondin
    if (gameMap->chunks[(int)roundf(co.y)]->velocity != 0 && gameMap->surfaces[(int)roundf(co.y)] == RIVER)
    {
        // Trouver le rondin sur lequel le joueur se trouve
        data *objects = gameMap->chunks[(int)roundf(co.y)]->objects;
        if (objects && objects->size > 0)
        {
            for (int i = 0; i < objects->size; i++)
            {
                if (objects->types[i] != 0)
                {
                    int object_size = len_movable(objects->types[i]);
                    float start = objects->positions[i];
                    float end = objects->positions[i] + object_size;

                    if (co.x >= start && co.x < end)
                    {
                        float relative_pos = co.x - start;
                        float center_0_5 = 0.5f;
                        float center_1_5 = 1.5f;
                        float center_2_5 = 2.5f;

                        float dist_0_5 = fabs(relative_pos - center_0_5);
                        float dist_1_5 = fabs(relative_pos - center_1_5);
                        float dist_2_5 = fabs(relative_pos - center_2_5);

                        if (dist_0_5 <= dist_1_5 && dist_0_5 <= dist_2_5)
                        {
                            co.x = start + 0.5f;
                        }
                        else if (dist_1_5 <= dist_2_5)
                        {
                            co.x = start + 1.5f;
                        }
                        else
                        {
                            co.x = start + 2.5f;
                        }
                        break;
                    }
                }
            }
        }
    }
    return co;
}

/**
 * @brief Variable statique pour la limitation de vitesse des mouvements
 * Stocke le timestamp du dernier mouvement pour empêcher les mouvements trop rapides
 */
static float last_movement_time = -1.0f;

int play(map *gameMap, int direction, int *rollLink)
{
    // Vérification de la limitation de vitesse (sauf pour ATTENDRE)
    if (direction != ATTENDRE)
    {
        float current_time = get_time();

        if (last_movement_time >= 0.0f && (current_time - last_movement_time) < TICKS)
        {
            return 2; // Mouvement trop rapide, on attend
        }

        last_movement_time = current_time;
    }

    // Calculer la nouvelle position potentielle du joueur
    coord next = gameMap->player;
    switch (direction)
    {
    case ATTENDRE: // Attendre sans bouger
        break;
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
    
    // Corriger la position du joueur
    next = correct_position(next, gameMap);

    // Vérifier les limites de la zone exploitable (couloir central)
    if (direction != ATTENDRE && (next.x < (WIDTH - WIDTH_EXPLOITABLE) / 2 || next.x >= (WIDTH + WIDTH_EXPLOITABLE) / 2 || next.y < 0 || next.y >= LENGTH))
    {
        return 0; // Mouvement impossible
    }

    // Si on attend, vérifier s'il y a un obstacle sur la route qui nous percute
    if (direction == ATTENDRE)
    {
        if (is_valid(gameMap, next, 0) == deadly)
        {
            return -1;
        }
        else if (gameMap->surfaces[(int)roundf(gameMap->player.y)] == RIVER &&
                 (gameMap->player.x < (WIDTH - WIDTH_EXPLOITABLE) / 2 || gameMap->player.x >= (WIDTH + WIDTH_EXPLOITABLE) / 2))
        {
            return -1;
        }
        else
        {
            return 1;
        } // Attente réussie
    }

    // Vérifier si la case est mortelle (obstacle, eau, etc.)
    if (is_valid(gameMap, next, 0) == deadly)
        return -1; // Mort

    // Vérifier si la case est bloquée (arbre, mur, etc.)
    if (is_valid(gameMap, next, 0) == blocked)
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
    }

    // Gestion des powerups (nouvelle structure)
    int found_powerup = 0;
    int powerup_index = -1;
    data *powerups = gameMap->chunks[(int)roundf(gameMap->player.y)]->powerups;
    if (powerups && powerups->size > 0)
    {
        for (int i = 0; i < powerups->size; i++)
        {
            if (powerups->positions[i] - 0.5 <= gameMap->player.x && powerups->positions[i] + 0.5 >= gameMap->player.x && powerups->types[i] != 0)
            {
                found_powerup = 1;
                powerup_index = i;
                break;
            }
        }
    }
    if (found_powerup)
    {
        gameMap->argent += 1;
        powerups->types[powerup_index] = 0;
    }

    return 1; // Mouvement réussi
}