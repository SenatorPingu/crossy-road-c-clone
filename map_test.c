#include "map.h"

#ifndef TEST
#define TEST
int main(void){

    //test de création de chunk
    chunk* c = generate_chunk();
    print_chunk(c);

    //test de création de map
    map* m = init_map();
    print_map(m);

    //libération de mémoire (à rajouter)
    return 0;
}

#endif
