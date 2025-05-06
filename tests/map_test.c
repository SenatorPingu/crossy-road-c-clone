#include "../src/map.h"

#ifndef TESTS_MAP
#define TESTS_MAP
int main(void){

    //test de création de chunk
    int surface = 2;
    chunk* c = generate_chunk(surface);
    print_chunk(c);

    //test de création de map
    map* m = init_map();
    print_map(m);

    //libération de mémoire (à rajouter)
    free_chunk(c);
    free_map(m);
    printf("toute la mémoire a bien été libérée\n");
    return 0;
}
#endif
