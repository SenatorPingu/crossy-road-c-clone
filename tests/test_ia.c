#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/ia_1.h"
#include "../src/regles.h"
#include "../src/ia_simple.h"


int main()
{
    map *m = init_map();
    int game_over = 0;
    int score = 0;
    float time = get_time();
    int rollLink;

    // Boucle principale du jeu
    while (!game_over)
    {
        // Déplacement automatique des objets à chaque tick
        free(move_objects(m, time));
        time = get_time();

        clear(); // Rafraîchir l'affichage

        // Affichage HUD
       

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
            int res = play(m, direction, &rollLink);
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
}
