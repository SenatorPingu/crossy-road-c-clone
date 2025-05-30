#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/regles.h"
#include "../src/ia_simple.h"


int main(){
   
    // Création de la map
    map *m = init_map();
    int game_over = 0;
    int score = 0;
    int ticks_max = 200;
    int path_index = 0;
    int *path = NULL;
    int path_length = 0;

    // Boucle principale du jeu
    while (!game_over)
    {
        // Déplacement automatique des objets à chaque tick
        float time = get_time();
        free(move_objects(m, time-TICKS));

        if (path_index >= path_length) {
            if (path != NULL) {
                free(path);
            }
            path_index = 0;
            path = find_path_simple(m, ticks_max, &path_length);
            
            if (path == NULL || path_length == 0) {
                break;
            }
            print_path_simple(path, path_length);
        }
        
        int move = path[path_index];
        path_index++;

        if (move != ATTENDRE)
        {
            int rollLink = 0;
            int res = play(m, move, &rollLink);
            if (res == 1)
            {
               printf("mouvement reussi\n");
            }
            
            else
            {
                game_over = 1;
                printf("mouvement echoue\n");
            }
        }
    }

    // Libération de la mémoire
    printf("Sauce barbecue\n");
    free_map(m);
    if (path != NULL) {
        free(path);
    }
    return 0;
}

