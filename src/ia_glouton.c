#include "ia_glouton.h"

// IA gloutonne : priorité Nord, sinon Est, Ouest, Sud, sinon Attend
int get_greedy_move(map *gameMap) {
    coord pos = gameMap->player;
    // Ordre de priorité : NORD > EST > OUEST > SUD > ATTENDRE
    int directions[5] = {NORD, EST, OUEST, SUD, ATTENDRE};
    for (int i = 0; i < 5; i++) {
        if (is_valid_move(gameMap, pos, directions[i], 0) == 1) {
            return directions[i];
        }
    }
    // Si aucun mouvement n'est possible, attendre
    return ATTENDRE;
}
