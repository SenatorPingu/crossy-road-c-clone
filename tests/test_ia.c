#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/ia_1.h"
#include "../src/regles.h"
#include "../src/ia_simple.h"


int main()
{
   
    // Création de la map
    map *m = init_map();
    int game_over = 0;
    int score = 0;
    int ticks_max = 500;
    int path_index = 0;
    int *path = NULL;
    int path_length = 0;

    // Boucle principale du jeu
    while (!game_over)
    {
        path = find_path_simple(m, ticks_max, &path_length);
        if (path == NULL || path_length == 0)
        {
            printf("Aucun chemin trouvé !\n");
            game_over = 1;
            break;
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
