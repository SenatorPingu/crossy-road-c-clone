#include <ncurses.h>
#include <stdlib.h>
#include <string.h>
#include "conventions.h"
#include "map.h"
#include "regles.h"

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

int main()
{
    // Initialize ncurses
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    start_color();

    if (has_colors())
    {
        init_pair(1, COLOR_RED, COLOR_BLACK);     // obstacles
        init_pair(2, COLOR_YELLOW, COLOR_BLACK);  // powerups
        init_pair(3, COLOR_GREEN, COLOR_BLACK);   // pelouse
        init_pair(4, COLOR_CYAN, COLOR_BLACK);    // joueur (ancien)
        init_pair(5, COLOR_WHITE, COLOR_BLACK);   // route
        init_pair(6, COLOR_BLUE, COLOR_BLACK);    // rivière
        init_pair(7, COLOR_MAGENTA, COLOR_BLACK); // rails
        init_pair(8, COLOR_YELLOW, COLOR_BLUE);   // joueur très visible
    }

    // Création de la map
    map *m = init_map();
    int game_over = 0;
    int score = 0;

    // Boucle principale du jeu
    while (!game_over)
    {
        // clear();
        //  Affichage HUD
        attron(A_BOLD);
        mvprintw(0, 2, "Crossy Road - Flèches pour bouger, Q pour quitter");
        attroff(A_BOLD);
        mvprintw(1, 2, "Score: %d", score);

        // Affichage des légendes des symboles
        mvprintw(LENGTH + 4, 2, "@:Joueur  #,¤,O,X:Obstacle  *:Powerup  .:Pelouse  =:Route  ~:Riviere  H:Rails");

        // Affichage du type de case sous le joueur
        int surface = m->surfaces[m->player.y];
        char *type_case = "";
        switch (surface)
        {
        case LAWN:
            type_case = "Pelouse";
            break;
        case ROAD:
            type_case = "Route";
            break;
        case RIVER:
            type_case = "Riviere";
            break;
        case RAILS:
            type_case = "Rails";
            break;
        default:
            type_case = "Inconnu";
            break;
        }
        mvprintw(LENGTH + 1, 2, "Case actuelle : %s   ", type_case);
        refresh();

        // Affichage de la map
        afficher_map_ncurses(m);

        int ch = getch();
        int direction = -1;
        if (ch == KEY_UP)
            direction = NORD;
        else if (ch == KEY_DOWN)
            direction = SUD;
        else if (ch == KEY_LEFT)
            direction = OUEST;
        else if (ch == KEY_RIGHT)
            direction = EST;
        else if (ch == 'q' || ch == 'Q')
            break;

        refresh();
        if (direction != -1)
        {
            int res = play(m, direction);
            // Si le déplacement est possible, on incrémente le score
            if (res == -1)
            {
                // Si le joueur est mort, on affiche un message et on sort de la boucle
                mvprintw(LENGTH + 3, 2, "Vous etes mort ! Appuyez sur une touche pour quitter.");
                refresh(); // Ajout de refresh pour mettre à jour l'écran
            }
            else if (res == 0)
            {
                mvprintw(LENGTH + 3, 2, "Deplacement impossible ! Appuyez sur une touche pour continuer.");
                refresh(); // Ajout de refresh pour mettre à jour l'écran
            }
            if (res >= 0)
            {
                score++;
            }
            else
            {
                // Si le déplacement n'est pas possible, vérifier si le joueur est mort
                // On considère ici que play retourne 0 si le joueur meurt ou ne peut pas bouger
                attron(COLOR_PAIR(3));
                mvprintw(LENGTH + 2, 2, "Game Over! Appuyez sur une touche pour quitter.");
                attroff(COLOR_PAIR(3));
                refresh();
                getch();
                game_over = 1;
            }
        }
    }

    // Libération de la mémoire
    printf("Sauce barbecue\n");
    free_map(m);
    endwin();
    return 0;
}