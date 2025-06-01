#include <assert.h>
#include <stdio.h>
#include "../src/map.h"

void test_generate_chunk(void) {
    chunk* c = generate_chunk(0, 0);
    assert(c != NULL);
    assert(c->objects != NULL);
    assert(c->powerups != NULL);
    free_chunk(c);
}

void test_init_map_and_free(void) {
    map* m = init_map();
    assert(m != NULL);
    assert(m->chunks != NULL);
    assert(m->surfaces != NULL);
    free_map(m);
}

void test_one_roll(void) {
    map* m = init_map();
    int old_surface = m->surfaces[1];
    one_roll(m, m->score);
    assert(m->surfaces[0] == old_surface || LENGTH == 1);
    free_map(m);
}

void test_move_objects(void) {
    map* m = init_map();
    free(move_objects(m, 0.0f));
    free_map(m);
}

void test_free_chunk_empty(void) {
    chunk* c = malloc(sizeof(chunk));
    c->objects = malloc(sizeof(data));
    c->powerups = malloc(sizeof(data));
    c->objects->positions = NULL;
    c->objects->types = NULL;
    c->powerups->positions = NULL;
    c->powerups->types = NULL;
    free_chunk(c);
}

int main(void) {
    printf("Test generate_chunk...\n");
    test_generate_chunk();
    printf("OK\n");

    printf("Test init_map and free_map...\n");
    test_init_map_and_free();
    printf("OK\n");

    printf("Test one_roll...\n");
    test_one_roll();
    printf("OK\n");

    printf("Test move_objects...\n");
    test_move_objects();
    printf("OK\n");

    printf("Test free_chunk with empty data...\n");
    test_free_chunk_empty();
    printf("OK\n");

    printf("Tous les tests sont passés !\n");
    return 0;
}
