#ifndef AUDIO_H
#define AUDIO_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <stdbool.h>
#include <stdlib.h>

typedef struct _SoundInstance{
    Mix_Chunk *sound;
    int channel;
}SoundInstance;

/**
 * @brief Initialise le système audio avec SDL_mixer.
 *
 * Initialise SDL_mixer avec une fréquence de 44100 Hz, un format audio par défaut,
 * deux canaux (stéréo) et une taille de buffer de 2048 octets.
 *
 * @return true si l'initialisation réussit, false sinon.
 */
bool init_audio(void);

/**
 * @brief Charge un effet sonore depuis un fichier WAV.
 *
 * @param path Chemin vers le fichier audio.
 * @return Un pointeur vers le SoundInstance chargé, ou NULL en cas d'erreur.
 */
SoundInstance* load_sound(const char* path);

/**
 * @brief Joue un effet sonore sur le premier canal disponible.
 *
 * @param[in,out] instance Pointeur vers le Mix_Chunk à jouer dont la valeur
 * channel est modifiée à la valeur de la channel sur lequel le son est joué.
 */
void play_sound(SoundInstance* instance);

/**
 * @brief Charge une musique depuis un fichier.
 *
 * @param path Chemin vers le fichier musical (ex: MP3, OGG).
 * @return Un pointeur vers le Mix_Music chargé, ou NULL en cas d'erreur.
 */
Mix_Music* load_music(const char* path);

/**
 * @brief Joue une musique en boucle indéfinie.
 *
 * @param music Pointeur vers le Mix_Music à jouer.
 */
void play_music(Mix_Music* music);

/**
 * @brief Libère les ressources audio et ferme SDL_mixer.
 *
 * @param sound Pointeur vers le Mix_Chunk à libérer.
 * @param music Pointeur vers le Mix_Music à libérer.
 */
void clean_audio(SoundInstance* instance, Mix_Music* music);

#endif
