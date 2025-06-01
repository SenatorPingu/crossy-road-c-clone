#include "audio.h"

bool init_audio(void){
    if(Mix_OpenAudio(44100,MIX_DEFAULT_FORMAT,2,2048) < 0){
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"Erreur initialisation SDL_mixer : %s\n",Mix_GetError());
        return false;
    }
    return true;
}

SoundInstance* load_sound(const char *path){
    //chargement du son
    Mix_Chunk *sound = Mix_LoadWAV(path); 
    if(!sound){
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"Erreur chargement son %s : %s\n",path,Mix_GetError());
    }
    //ajout dans la structure
    SoundInstance* instance = malloc(sizeof(SoundInstance));
    instance->channel = -1; //on met channel à -1 (c'est aussi la valeur si le son a pas pu être joué)
    instance->sound = sound;
    return instance;
}

void play_sound(SoundInstance *instance){
    instance->channel = Mix_PlayChannel(-1,instance->sound,0);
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

void clean_audio(SoundInstance *instance, Mix_Music *music){
    if(instance){
        Mix_FreeChunk(instance->sound);
        free(instance);
    }
    if(music){
        Mix_FreeMusic(music);
    }
    Mix_CloseAudio();
}
