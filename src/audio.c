#include "audio.h"

bool init_audio(){
    if(Mix_OpenAudio(44100,MIX_DEFAULT_FORMAT,2,2048) < 0){
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"Erreur initialisation SDL_mixer : %s\n",Mix_GetError());
        return false;
    }
    return true;
}

Mix_Chunk* load_sound(const char *path){
    Mix_Chunk *sound = Mix_LoadWAV(path); 
    if(!sound){
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"Erreur chargement son %s : %s\n",path,Mix_GetError());
    }
    return sound;
}

void play_sound(Mix_Chunk *sound){
    Mix_PlayChannel(-1,sound,1);
}

Mix_Music* load_music(const char *path){
    Mix_Music *music = Mix_LoadMUS(path);
    if(!music){
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"Erreur chargement musique %s : %s\n",path,Mix_GetError());
    }
    return music;
}

void play_music(Mix_Music *music){
    if(Mix_PlayMusic(music,-1)){
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"Erreur lecture musique %s\n",Mix_GetError());
    }
}

void clean_audio(Mix_Chunk *sound, Mix_Music *music){
    if(sound){
        Mix_FreeChunk(sound);
    }
    if(music){
        Mix_FreeMusic(music);
    }
    Mix_CloseAudio();
}
