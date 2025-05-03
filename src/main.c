#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include "gl.h"

//// Mise en place ////

// Fenêtre
SDL_Window *window;
SDL_GLContext openGLContext;
const int WIDTH = 1280;
const int HEIGHT = 720;

// Secondaire
void openGL_info(void) {
    printf("Vendor : %s\n", glGetString(GL_VENDOR));
    printf("Renderer : %s\n", glGetString(GL_RENDERER));
    printf("Version : %s\n", glGetString(GL_VERSION));
    printf("Shading Language : %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));
}

//// Main ////
int main() {
    /// Initialisation SDL ///
    if (SDL_Init(SDL_INIT_EVERYTHING)) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in init: %s", SDL_GetError());
        exit(-1);
    }
    atexit(SDL_Quit);

    // Configuration des attributs OpenGL
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24); // Fixé à 24 bits - A voir plus tard

    // Fenêtrage
    window = SDL_CreateWindow("Demo tuto SDL/OpenGL",
                SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
                WIDTH, HEIGHT,
                SDL_WINDOW_OPENGL);
    if (!window) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in window init: %s", SDL_GetError());
        exit(-1);
    }

    openGLContext = SDL_GL_CreateContext(window);
    if (!openGLContext) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in openGL context creation: %s", SDL_GetError());
        exit(-1);
    }

    // Initialisation de glad 2 (gl)
    if (!gladLoadGL((GLADloadfunc) SDL_GL_GetProcAddress)) { // Je suis pas sûr de cette fonction de chargement
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in glad 2 init: %s", SDL_GetError());
        exit(-1);
    }

    openGL_info(); // Temporaire

    // SDL_Renderer *renderer;
    // renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    // if (!renderer) {
    //     SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in renderer init: %s", SDL_GetError());
    //     exit(-1);
    // }

    /// Boucle d'événement ///
    SDL_Event event;
    int running = 1;

    while (running) {
        if (SDL_PollEvent(&event)) {
            switch (event.type) {
            case SDL_QUIT:
                running = 0;
                break;
            case SDL_KEYDOWN:
                switch (event.key.keysym.sym) {
                case SDLK_DOWN:
                    printf("Hi key down was pressed\n");
                    break;
                }
                break;
            
            /// Gestion des autres événements ///
            default:
                break;
            }
        }

        /// Action des mobs & gestion des interactions ///

        /// Changement des états du jeu ///

        /// Rendu graphique ///
        SDL_GL_SwapWindow(window);

    }

    // Zone de libération mémoire avant clôture
    SDL_GL_DeleteContext(openGLContext);
    SDL_DestroyWindow(window);

    return 0;
}