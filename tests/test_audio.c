#include "../src/audio.h"
#include <assert.h>
#include <stdio.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>

void test_init_audio() {
    assert(init_audio());
}

void test_music() {
    Mix_Music *music = load_music("sons/musiques/musique1.wav");
    assert(music != NULL);
    play_music(music);

    // On attend un peu pour entendre la musique (ex : 3 secondes)
    SDL_Delay(3000);

    Mix_FreeMusic(music);
}

void test_sound() {
    Mix_Chunk *sound = load_sound("sons/vehicules/alerte_train.wav");
    assert(sound != NULL);
    play_sound(sound);

    // On attend la fin du son (ex : 1 seconde)
    SDL_Delay(1000);

    Mix_FreeChunk(sound);
}

int main(void) {
    printf("\n========= TEST DE L'AUDIO ===============\n");

    test_init_audio();
    printf("initialisation ok\n");

    test_music();
    printf("musique ok\n");

    test_sound();
    printf("son ok\n");

    // Nettoyage final
    Mix_CloseAudio();
    SDL_Quit();

    printf("\n");

    return 0;
}
