#include "../src/audio.h"
#include <assert.h>
#include <stdio.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>

void test_init_audio(void) {
    assert(init_audio());
}

void test_music(void) {
    Mix_Music *music = load_music("sons/musiques/musique1.wav");
    assert(music != NULL);
    play_music(music);

    // On attend un peu pour entendre la musique (ex : 3 secondes)
    SDL_Delay(3000);

    Mix_FreeMusic(music);
}

void test_sound(void) {
    SoundInstance *instance = load_sound("sons/vehicules/alerte_train.wav");
    assert(instance != NULL);
    play_sound(instance);
    assert(instance->channel != -1);
    // On attend la fin du son (ex : 1 seconde)
    SDL_Delay(1000);
    Mix_FreeChunk(instance->sound);
    free(instance);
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
