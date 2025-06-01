#include "affichage.h"
#include "map.h"
#include <ncurses.h>

// Affiche la map dans le terminal avec ncurses
void afficher_map_ncurses(map *m)
{
    for (int y = 0; y < LENGTH; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            char c = ' ';
            int color = 0;
            // Affichage du joueur
            if ((int)roundf(m->player.x) == x && (int)roundf(m->player.y) == y)
            {
                c = '@';
                color = 8; // joueur très visible
            }
            else {
                // Vérifier s'il y a un objet à cette position
                int found_object = 0;
                int object_type = 0;
                if (m->chunks[y]->objects && m->chunks[y]->objects->size > 0) {
                    for (int i = 0; i < m->chunks[y]->objects->size; i++) {
                        if ((int)(m->chunks[y]->objects->positions[i]) == x && m->chunks[y]->objects->types[i] != 0) {
                            found_object = 1;
                            object_type = m->chunks[y]->objects->types[i];
                            break;
                        }
                    }
                }
                if (found_object) {
                    if (m->surfaces[y] == RIVER) {
                        c = '=';   // Tronc
                        color = 4;
                    } else if (m->surfaces[y] == ROAD) {
                        c = 'X';   // Véhicule
                        color = 4;
                    } else if (m->surfaces[y] == RAILS) {
                        c = 'T';   // Train
                        color = 4;
                    } else if (m->surfaces[y] == LAWN) {
                        c = 'O';   // Obstacle
                        color = 4;
                    }
                    color = 1;
                } else {
                    // Vérifier s'il y a un powerup à cette position
                    int found_powerup = 0;
                    if (m->chunks[y]->powerups && m->chunks[y]->powerups->size > 0) {
                        for (int i = 0; i < m->chunks[y]->powerups->size; i++) {
                            if ((int)(m->chunks[y]->powerups->positions[i]) == x && m->chunks[y]->powerups->types[i] != 0) {
                                found_powerup = 1;
                                break;
                            }
                        }
                    }
                    if (found_powerup) {
                        c = '*'; // Powerup
                        color = 2;
                    } else {
                        // Affichage du type de surface
                        switch (m->surfaces[y])
                        {
                        case LAWN:
                            c = '.';
                            color = 3;
                            break;
                        case ROAD:
                            c = '=';
                            color = 5;
                            break;
                        case RIVER:
                            c = '~';
                            color = 6;
                            break;
                        case RAILS:
                            c = 'H';
                            color = 7;
                            break;
                        default:
                            c = ' ';
                            color = 0;
                            break;
                        }
                    }
                }
            }
            if (color > 0)
                attron(COLOR_PAIR(color));
            // Inverser l'affichage verticalement
            mvaddch((LENGTH - 1 - y) + 1, x + 1, c);
            if (color > 0)
                attroff(COLOR_PAIR(color));
        }
    }
}
