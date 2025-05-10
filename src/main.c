#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include "gl.h"
#include <cglm/cglm.h>
#include <time.h>

#include "app_elem.h"
#include "shader.h"
#include "camera.h"

/* Note pour le groupe :
Mis à part les commentaires qui sont en français,
les noms de fonctions seront en anglais par cohérence avec
les fonctions SDL qui le sont aussi et les tutoriels suivis */

//// Mise en place ////
// Variables globales
App *gApp;
Mesh3D *gMesh1;

//const int WIDTH = 1280;  // 1280 - 640 -
//const int HEIGHT = 720; //  720 - 480 -

// Secondaire
void openGL_info(void) {
    printf("Vendor : %s\n", glGetString(GL_VENDOR));
    printf("Renderer : %s\n", glGetString(GL_RENDERER));
    printf("Version : %s\n", glGetString(GL_VERSION));
    printf("Shading Language : %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));
}
//

// Initialisation
void InitializeProgram(App* app) {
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

    // Initialisation de l'application
    gMesh1 = create_mesh();

    // Fenêtrage
    app->window = SDL_CreateWindow("Demo tuto SDL/OpenGL",
                                    SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
                                    app->scrWidth, app->scrHeight,
                                    SDL_WINDOW_OPENGL);
    if (!app->window) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in window init: %s", SDL_GetError());
        exit(-1);
    }

    app->openGLContext = SDL_GL_CreateContext(app->window);
    if (!app->openGLContext) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in openGL context creation: %s", SDL_GetError());
        exit(-1);
    }

    // Initialisation de glad 2 (gl)
    if (!gladLoadGL((GLADloadfunc) SDL_GL_GetProcAddress)) { // Je suis pas sûr de cette fonction de chargement
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in glad 2 init: %s", SDL_GetError());
        exit(-1);
    }

    openGL_info(); // Temporaire

    // Initialisation de la caméra 0
    //cam0 = create_default_cam();
    vec3 camEye0 = {0.0f, 2.0f, 0.0f};
    vec3 camViewDir0 = {0.0f, -0.75f, -1.0f};
    vec3 camUpVect = {0.0f, 1.0f, 0.0f};
    app->cam = create_camera(&camEye0, &camViewDir0, &camUpVect, DEF_CAM_SPEED, DEF_FOV, DEF_NEAR_VISION_LIMIT, DEF_FAR_VISION_LIMIT);

    // SDL_Renderer *renderer;
    // renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    // if (!renderer) {
    //     SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in renderer init: %s", SDL_GetError());
    //     exit(-1);
    // }
}

// Recherche et Gestion d'erreurs - OpenGL
void GLClearAllErrors(void) {
    while (glGetError() != GL_NO_ERROR) {}
}

int GLCheckErrorStatus(const char* function, int line) {
    GLenum error;
    while ((error = glGetError())) {
        printf("OpenGL Error: %d\nLine : %d\nFunction: %s\n\n",
                error,
                line,
                function);
        return 1;
    }
    return 0;
}

#define GLCheck(x) { GLClearAllErrors(); x; GLCheckErrorStatus(#x, __LINE__); }

void VertexSpecification(Mesh3D *mesh) {
    // CPU
    const GLfloat vertexProperties[] = {
        //x      y      z     r     g     b
        // Face avant
        // Vertex 0 - (Bottom-Left)
        -0.5f, -0.5f,  0.5f, 1.0f, 0.0f, 0.0f,
        // Vertex 1 - (Bottom-Right)
         0.5f, -0.5f,  0.5f, 0.0f, 1.0f, 0.0f,
        // Vertex 2 - (Top-left)
        -0.5f,  0.5f,  0.5f, 0.0f, 0.0f, 1.0f, 
        // Vertex 3 - (Top-right)
         0.5f,  0.5f,  0.5f, 1.0f, 1.0f, 0.0f,

        /// Face arrière
        // Vertex 4 - (Bottom-Left)
        -0.5f, -0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
        // Vertex 5 - (Bottom-Right)
         0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f,
        // Vertex 6 - (Top-left)
        -0.5f,  0.5f, -0.5f, 1.0f, 1.0f, 0.0f, 
        // Vertex 7 - (Top-right)
         0.5f,  0.5f, -0.5f, 0.0f, 0.0f, 1.0f
    };
    /* La règle de la main droite va bientôt faire son retour
    car elle va déterminer le "sens" des faces des triangles
    */

    // Element Buffer Object Data
    const GLuint elementBufferData[] = {2,0,1, 3,2,1, 5,4,6, 5,6,7, 1,5,3, 3,5,7, 0,2,4, 2,6,4, 2,3,6, 3,7,6, 4,1,0, 1,4,5};

    // GPU
    glGenVertexArrays(1, &mesh->vertexArrayObject);
    glBindVertexArray(mesh->vertexArrayObject);

    // Génération des Vertex Buffer Object (VBOs)
    glGenBuffers(1, &mesh->vertexBufferObject);
    glBindBuffer(GL_ARRAY_BUFFER, mesh->vertexBufferObject);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertexProperties), vertexProperties, GL_STATIC_DRAW);

    // Propriété - Position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(GLfloat)*6, NULL);
    // Propriété - Couleur
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(GLfloat)*6, (GLvoid*) (sizeof(GLfloat)*3));

    // Génération de l'Element Buffer Object (EBO)
    glGenBuffers(1, &mesh->elementBufferObject);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh->elementBufferObject);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(elementBufferData), elementBufferData, GL_STATIC_DRAW);

    // Fin - Unbind & Disable
    glBindVertexArray(0);
    glDisableVertexAttribArray(0);
    glDisableVertexAttribArray(1);
}

// Program Object (Shaders)
const char *LoadShaderAsString(char *filename) {
    // Ouverture du fichier et vérification
    FILE *f = fopen(filename, "r");
    if (!f) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error when opening a file for a shader : %s", SDL_GetError());
    }

    // Lecture du fichier
    fseek(f, 0, SEEK_END); // 0 octet à partir de la fin
    int length = ftell(f);
    fseek(f, 0, SEEK_SET); // Retour au début

    char *buffer = (char *) malloc((length+1)*sizeof(char));
    size_t read_size = fread(buffer, 1, length, f);
    buffer[read_size] = '\0';

    // Fermeture du fichier et vérification
    if (fclose(f)) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error when closing a file for a shader : %s", SDL_GetError());
    }

    // Retour
    return (const char *) buffer; // Ne pas oublier de libérer après utilisation !
}

GLuint CompileShader(GLuint type, const char* source) {
    GLuint shaderObject;
    
    if (type == GL_VERTEX_SHADER) {
        shaderObject = glCreateShader(GL_VERTEX_SHADER);
    } else if (type == GL_FRAGMENT_SHADER) {
        shaderObject = glCreateShader(GL_FRAGMENT_SHADER);
    } else {
        // Cas supplémentaire
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in CompileShader with invalid type : %s", SDL_GetError());
        exit(-1);
    }

    glShaderSource(shaderObject, 1, &source, NULL);
    glCompileShader(shaderObject);

    GLint success;
    glGetShaderiv(shaderObject, GL_COMPILE_STATUS, &success);
    if (success == GL_FALSE) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in shaderObject compilation: %s", SDL_GetError());
        exit(-1);
    }

    return shaderObject;
}

GLuint CreateShaderProgram(const char* vertexshaderSource, const char* fragmentshaderSource) {
    GLuint programObject = glCreateProgram();

    GLuint vertexShader = CompileShader(GL_VERTEX_SHADER, vertexshaderSource);
    GLuint fragmentShader = CompileShader(GL_FRAGMENT_SHADER, fragmentshaderSource);

    glAttachShader(programObject, vertexShader);
    glAttachShader(programObject, fragmentShader);
    glLinkProgram(programObject);

    // Validation
    glValidateProgram(programObject);

    // Suppression - Libération
    glDetachShader(programObject, vertexShader);
    glDetachShader(programObject, fragmentShader);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return programObject;
}

void CreateGraphicsPipeline(void) {
    const char *vertexShaderSource = LoadShaderAsString("shaders/shader.vs");
    const char *fragmentShaderSource = LoadShaderAsString("shaders/shader.fs");

    gApp->graphicsPipelineShaderProgram = CreateShaderProgram(vertexShaderSource, fragmentShaderSource);

    free((void *) vertexShaderSource); // (void *) pour retirer un warning
    free((void *) fragmentShaderSource);
}

void PreDraw(void) {
    glEnable(GL_DEPTH_TEST);
    //glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);

    glViewport(0, 0, gApp->scrWidth, gApp->scrHeight);
    glClearColor(0.5f, 0.25f, 1.0f, 1.0f);

    glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT); // Réinitialisation écran

    glUseProgram(gApp->graphicsPipelineShaderProgram);
    
    /* /!\ On peut avoir de l'ortho ou de la perspective !!!!
    Se renseigner plus, si ça se trouve on peut passer de l'un à l'autre
    d'un coup de matrice. /!\ */
    // Pour ce premier essai, je tente la perspective avec le tuto

    /// MatrixModelTransformation - Local coords & Rotation
    // Coordonnées locales
    mat4 mModel;
    glm_mat4_identity(mModel);
    vec3 offset = {0.0f, 0.25f, -3.0f};
    glm_translate(mModel, offset);

    // Rotation - Tournons, tournons...
    float rotAngle = glm_rad(2.f*25.f);
    vec3 yAxis = {0.0f, 1.0f, 0.0f};
    glm_rotate(mModel, rotAngle, yAxis);
    
    /* Fin du fun.
    Coordonnées locales
    mat4 mModel;
    glm_mat4_identity(mModel);
    double clockOffset = (double) (1000 * clock() / CLOCKS_PER_SEC);   
    float yOffset = (float) (sin(clockOffset/20));
    vec3 offset = {0.0f, 0.25f*yOffset, -3.0f};
    glm_translate(mModel, offset);

    // Rotation - Tournons, tournons...
    float rotAngle = glm_rad(2.f*clockOffset);
    vec3 yAxis = {0.0f, 1.0f, 0.0f};
    glm_rotate(mModel, rotAngle, yAxis);

    // Changement d'échelle (Scale) - Etirons, compressons...
    float squishXOffset = (float) (sin(clockOffset/30+17));
    float squishYOffset = (float) (sin(clockOffset/50+42));
    float squishZOffset = (float) (sin(clockOffset/25));
    vec3 scaleVec = {squishXOffset*squishXOffset, squishYOffset*squishYOffset, squishZOffset*squishZOffset}; */
    vec3 scaleVec = {1.0f, 1.0f, 1.0f};
    glm_scale(mModel, scaleVec);

    // Donne une "location" pour la matrice du modèle
    GLint modelMatrixLocation = glGetUniformLocation(gApp->graphicsPipelineShaderProgram, "u_ModelMatrix");
    if (modelMatrixLocation >= 0) {
        glUniformMatrix4fv(modelMatrixLocation, 1, GL_FALSE, &mModel[0][0]);
    } else {
        printf("Error while trying to get a location for a uniform.\n");
    }

    // Mise en place de la caméra
    mat4 mView;
    getViewMatrix(gApp->cam, &mView);

    // Donne une "location" pour la matrice de vue caméra
    GLint viewMatrixLocation = glGetUniformLocation(gApp->graphicsPipelineShaderProgram, "u_ViewMatrix");
    if (viewMatrixLocation >= 0) {
        glUniformMatrix4fv(viewMatrixLocation, 1, GL_FALSE, &mView[0][0]);
    } else {
        printf("Error while trying to get a location for a uniform (u_ViewMatrix).\n");
    }

    // ProjectionMatrix - Ici, on a une Perspective
    mat4 mPerspective;
    glm_perspective(gApp->cam->fov, gApp->aspectRatio,
                    gApp->cam->nearVisionLimit, gApp->cam->farVisionLimit,
                    mPerspective);

    // Donne une "location" pour la matrice de projection
    GLint projectionMatrixLocation = glGetUniformLocation(gApp->graphicsPipelineShaderProgram, "u_Projection");
    if (projectionMatrixLocation >= 0) {
        glUniformMatrix4fv(projectionMatrixLocation, 1, GL_FALSE, &mPerspective[0][0]);
    } else {
        printf("Error while trying to get a location for a uniform.\n");
    }
}

void Draw(void) {
    glBindVertexArray(gMesh1->vertexArrayObject);

    // Rendu graphique des Elements (EBO)
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

    // Afin d'arrêter d'utiliser la graphicPipeline actuelle 
    glUseProgram(0);
}

void CR_Rendering(void) {
    PreDraw();
    Draw();

    // Mise à jour de l'écran
    SDL_GL_SwapWindow(gApp->window);
}

void CleanUp(void) {
    // Suppression de notre application
    destroy_Application(gApp);

    // Supression des objects d'OpenGL
    glDeleteBuffers(1, &gMesh1->vertexBufferObject);
    glDeleteVertexArrays(1, &gMesh1->vertexArrayObject);

    // SDL Quit - Dernière chose à faire
    SDL_Quit();
}

//// Main ////
int main(void) {
    // Démarrage de l'application
    gApp = create_Application(1280, 720);

    /// Initialisation SDL, OpenGL et autres ///
    InitializeProgram(gApp);

    /// VertexSpecification ///
    VertexSpecification(gMesh1);

    /// CreateGraphicsPipeline ///
    CreateGraphicsPipeline();

    /// Boucle d'événement ///
    // Blocage de la souris
    SDL_WarpMouseInWindow(gApp->window, gApp->scrWidth/2, gApp->scrHeight/2);
    SDL_SetRelativeMouseMode(SDL_TRUE);

    int mouseX = gApp->scrWidth/2;
    int mouseY = gApp->scrHeight/2;
    while (gApp->running) {
        SDL_Event event; // Rentré dans la boucle pour éviter des memory leaks ? /!\ A vérifier...

        if (SDL_PollEvent(&event)) {
            switch (event.type) {
            case SDL_QUIT:
                gApp->running = 0;
                break;
            case SDL_MOUSEMOTION:
                mouseX += event.motion.xrel;
                mouseY += event.motion.yrel;
                mouseLook(gApp->cam, mouseX, mouseY);
                break;
            case SDL_KEYDOWN:
                //if (!event.key.repeat) {
                    switch (event.key.keysym.sym) {
                    case SDLK_UP:
                        camMoveForward(gApp->cam);
                        break;
                    case SDLK_DOWN:
                        camMoveBackward(gApp->cam);
                        break;
                    case SDLK_RIGHT:
                        camMoveRight(gApp->cam);
                        break;
                    case SDLK_LEFT:
                        camMoveLeft(gApp->cam);
                        break;
                    case SDLK_x:
                        gApp->running = 0;
                        break;
                    }
                    break;
                //}
                
            /// Gestion des autres événements ///
            default:
                break;
            }
        }

        /// Action des mobs & gestion des interactions ///

        /// Changement des états du jeu ///

        /// Rendu graphique ///
        CR_Rendering();
    }

    // Zone de libération mémoire avant clôture
    CleanUp();

    return 0;
}