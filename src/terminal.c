#include <ncurses.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "conventions.h"
#include "map.h"
#include "regles.h"
#include "affichage.h"

int main()
{
    // Initialize ncurses
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    start_color();
    timeout(1000); // getch attend 1 seconde (1000 ms)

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
    float time = get_time();
    int rollLink, coinCollected;

    // Boucle principale du jeu
    while (!game_over)
    {
        // Déplacement automatique des objets à chaque tick
        free(move_objects(m, time));
        time = get_time();

        clear(); // Rafraîchir l'affichage

        // Affichage HUD
        attron(A_BOLD);
        mvprintw(0, 2, "Crossy Road - Fleches pour bouger, Q pour quitter");
        attroff(A_BOLD);
        mvprintw(1, 2, "Score: %d", score);

        // Affichage des légendes des symboles
        mvprintw(LENGTH + 4, 2, "@:Joueur  #,¤,O,X:Obstacle  *:Powerup  .:Pelouse  =:Route  ~:Riviere  H:Rails");

        // Affichage du type de case sous le joueur
        int surface = m->surfaces[(int)ceilf(m->player.y)];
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
            int res = play(m, direction, &rollLink, &coinCollected);
            if (res == -1)
            {
                mvprintw(LENGTH + 3, 2, "Vous etes mort ! Appuyez sur une touche pour quitter.");
                getch();
                refresh();
            }
            else if (res == 0)
            {
                mvprintw(LENGTH + 3, 2, "Deplacement impossible ! Appuyez sur une touche pour continuer.");
                getch();
                refresh();
            }
            if (res >= 0)
            {
                score++;
            }
            else
            {
                attron(COLOR_PAIR(3));
                mvprintw(LENGTH + 2, 2, "Game Over! Appuyez sur une touche pour quitter.");
                attroff(COLOR_PAIR(3));
                refresh();
                getch();
                game_over = 1;
            }
        }
        // usleep(1000000); // Pas nécessaire avec timeout(1000)
    }

    // Libération de la mémoire
    free_map(m);
    endwin();
    return 0;
}