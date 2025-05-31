#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/regles.h"
#include "../src/ia_antigabin.h"


int main(){
   
    // Création de la map
    map *m = init_map();
    int ticks_max = 300;
    int *path = NULL;
    int path_length = 0;

    // Utiliser la nouvelle fonction astar_find_path de ia_antigabin
    path = astar_find_path(m, m->player, GOAL, ticks_max, &path_length);

    // Vérifier si le chemin est valide
    if (path == NULL || path_length == 0) {
        printf("Aucun chemin trouvé!\n");
    } else {
        printf("Chemin trouvé de longueur %d\n", path_length);
        
        // Afficher les directions sans utiliser directions_to_coords
        printf("Directions: ");
        for(int i = 0; i < path_length; i++) {
            switch(path[i]) {
                case NORD: printf("N "); break;
                case EST: printf("E "); break;
                case SUD: printf("S "); break;
                case OUEST: printf("O "); break;
                case ATTENDRE: printf("A "); break;
                default: printf("? "); break;
            }
        }
        printf("\n");
        
        // Test des mouvements individuels (sans directions_to_coords)
        coord current_pos = m->player;
        for(int i = 0; i < path_length; i++) {
            int move = path[i];
            coord next_pos = current_pos;
            
            // Appliquer le mouvement
            switch(move) {
                case NORD: next_pos.y++; break;
                case EST:  next_pos.x++; break;
                case SUD:  next_pos.y--; break;
                case OUEST: next_pos.x--; break;
                case ATTENDRE: break;  // Position inchangée
            }
            
            // Vérifier si le mouvement est valide
            if(is_valid(m, next_pos, i) == 1) {
                printf("Mouvement %d valide\n", i);
                current_pos = next_pos;
            } else {
                printf("⚠️ Mouvement %d invalide: (%f,%f) -> (%f,%f)\n", 
                       i, current_pos.x, current_pos.y, next_pos.x, next_pos.y);
                break;  // Arrêter au premier mouvement invalide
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

