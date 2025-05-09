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
            if (m->player.x == x && m->player.y == y)
            {
                c = '@';
                color = 8; // joueur très visible
            }
            else if (m->chunks[y]->objects[x] != 0)
            {
                if (m->surfaces[y] == RIVER)
                {
                    c = '=';   // Tronc
                    color = 4; // joueur (ancien)
                }
                else if (m->surfaces[y] == ROAD)
                {
                    c = 'X';   // Véhicule
                    color = 4; // joueur (ancien)
                }
                else if (m->surfaces[y] == RAILS)
                {
                    c = 'T';   // Train
                    color = 4; // joueur (ancien)
                }
                else if (m->surfaces[y] == LAWN)
                {
                    c = 'O';   // Obstacle
                    color = 4; // joueur (ancien)
                }

                color = 1;
            }
            else if (m->chunks[y]->powerups[x] != 0)
            {
                c = '*'; // Powerup
                color = 2;
            }
            else
            {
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
            if (color > 0)
                attron(COLOR_PAIR(color));
            // Inverser l'affichage verticalement
            mvaddch((LENGTH - 1 - y) + 1, x + 1, c);
            if (color > 0)
                attroff(COLOR_PAIR(color));
        }
    }
}
