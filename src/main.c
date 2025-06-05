#include <SDL.h>
#include <SDL_image.h>
#include <stdio.h>
#include <stdbool.h>
#include "gl.h"
#include <cglm/cglm.h>
#include <time.h>

#include "conventions.h"
#include "app_elem.h"
#include "shader.h"
#include "camera.h"
#include "regles.h"
#include "ia_astar.h"
#include "fonts.h"

/* Note pour le groupe :
Mis à part les commentaires qui sont en français,
les noms de fonctions seront en anglais par cohérence avec
les fonctions SDL qui le sont aussi et les tutoriels suivis */

//// Mise en place ////
// Variables globales
App *gApp;
CrossyRoadGame *CRGame;
Mesh3D *gMeshLogo, *gMeshPlay, *gMeshHighScoreLogo, *gMeshTotCoinsLogo;
sqlite3 *db;
int isPlayerHuman = 1;
int isIA_ViewActive = 0;
int isCamFree = 0;
int camStyle = 0;
int nbCamStyles = 3;
int hasIntroMusicStarted = 0;
int introMusicID = 0;

Character **Energy_Font, **BackTo1982_Font;
const char *gameName = "Juste Crossy Road";

GLuint VAOText, VBOText;

//const int WIDTH = 1280;  // 1280 - 640 -
//const int HEIGHT = 720; //  720 - 480 -

float my_temp_mult = 0.1f;
float chicken_scale_mult = 0.5f;
vec3 yAxis = {0.0f, 1.0f, 0.0f};
mat4 u_textProj;

// Partie IA // (Oui c'est horrible de mettre ça là mais je veux une variable globale pour le moment)
int path_index = 0;
int *path = NULL;
int path_length = 0;
const int iaWaitInit = 6;
int iaWait = iaWaitInit;

// Constantes caméra
vec3 camEyePlateauJeu = {15.0f, 6.0f, 1.0f};
vec3 camViewDirPlateauJeu = {-0.5f, -0.9f, -1.0f};
vec3 camEyeMenu = {12.0f, 40.0f, 50.0f};
vec3 camViewDirMenu = {0.0f, 0.0f, -1.0f};
vec3 camEyeLerpRes;
vec3 camViewDirLerpRes;

// Secondaire
void openGL_info(void) {
    printf("Vendor : %s\n", glGetString(GL_VENDOR));
    printf("Renderer : %s\n", glGetString(GL_RENDERER));
    printf("Version : %s\n", glGetString(GL_VERSION));
    printf("Shading Language : %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));

    // Vérification MSAA (Multi-Sampling Anti-Aliasing)
    GLint ms_buff, ms_samp;
    glGetIntegerv(GL_SAMPLE_BUFFERS, &ms_buff);
    glGetIntegerv(GL_SAMPLES, &ms_samp);
    printf("Anti-aliasing | Buffers: %d, Samples: %d\n", ms_buff, ms_samp);
}

float signOf(int i) {
    if (i >= 0) {
        return 1.0f;
    } else {
        return -1.0f;
    }
}

float dist_between(coord a, coord b) {
    return sqrtf(powf((a.x - b.x), 2.0f) + 0.0f*powf((a.y - b.y), 2.0f));
}

// Merci aux personnes qui ont trouvé cette formule avant moi. Merci à toutes les personnes sur cette planète qui font de l'animation et utilisent les Easing Functions
float easeInOutBack(float x) {
    const float c1 = 1.70158f;
    const float c2 = c1 * 1.525f;

    return x < 0.5 ? (powf(2.0f*x, 2.0f) * ((c2+1.0f) * 2.0f * x - c2)) / 2.0f : (powf(2.0f*x-2.0f, 2.0f) * ((c2+1.0f) * (x * 2.0f - 2.0f) + c2) + 2.0f) / 2.0f;
}
//

// Initialisation
void InitializeProgram(App* app) {
    // Initialisation SDL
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
    
    // Préparation de l'anti-aliasing
    SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, 1);
    SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, 2); // Là c'est le min (Min : 2 / Max : 8)

    // Initialisation des meshes - à supprimer
    gMeshLogo = create_mesh();
    gMeshPlay = create_mesh();
    gMeshHighScoreLogo = create_mesh();
    gMeshTotCoinsLogo = create_mesh();

    // Fenêtrage
    app->window = SDL_CreateWindow("Juste Crossy Road",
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

    // openGL_info(); // Temporaire

    // Initialisation des fonts
    Energy_Font = create_font("fonts/Energy.ttf");
    BackTo1982_Font = create_font("fonts/Backto1982.ttf");
    // FromCartoonBlocks_Font = create_font("fonts/From Cartoon Blocks.ttf");

    // Initialisation de SDL Mixer
    bool success = init_audio();
    if (!success) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error when init SDL_Mixel: %s", SDL_GetError());
        exit(-1);
    }

    // Initialisation des shaders
    app->mainShader = create_shader();
    app->textShader = create_shader();
    
    // Initialisation de la caméra
    vec3 camEye0;
    vec3 camViewDir0;
    glm_vec3_copy(camEyeMenu, camEye0);
    glm_vec3_copy(camViewDirMenu, camViewDir0);
    vec3 camUpVect0 = {0.0f, 1.0f, 0.0f};

    // vec3 camEye1 = {910.f, 661.f, 34.65f};
    // vec3 camViewDir1 = {0.307f, -0.547f, -0.779f};
    // vec3 camUpVect1 = {0.0f, 1.0f, 0.0f};

    app->cam = create_camera(&camEye0, &camViewDir0, &camUpVect0, DEF_CAM_SPEED, DEF_FOV, DEF_NEAR_VISION_LIMIT, DEF_FAR_VISION_LIMIT);
    //app->cam = create_camera(&camEye1, &camViewDir1, &camUpVect1, DEF_CAM_SPEED, DEF_FOV, -DEF_FAR_VISION_LIMIT, DEF_FAR_VISION_LIMIT);
    setProjectionMatrix(app->cam, app->aspectRatio);

    // Matrice de projection pour le rendu de texte
    glm_ortho(0.0f, app->scrWidth, 0.0f, app->scrHeight, -1.0f, 1.0f, u_textProj);

    // Initialisation de la db
    db = ouvrir_connection(DB_NAME);

    // Initialisation jeu
    CRGame = create_CrossyRoadGame(db);

    // Initialisation Vision IA
    init_iaViewObj(CRGame, TICKS_MAX);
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

void MeshSpecification(Mesh3D *mesh) {
    // GPU
    glGenVertexArrays(1, &mesh->vertexArrayObject);
    glBindVertexArray(mesh->vertexArrayObject);

    // Génération des Vertex Buffer Object (VBOs)
    glGenBuffers(1, &mesh->vertexBufferObject);
    glBindBuffer(GL_ARRAY_BUFFER, mesh->vertexBufferObject);
    glBufferData(GL_ARRAY_BUFFER, (6 * mesh->vertexCount * sizeof(GLfloat)), (const void*) (mesh->vertexProperties), GL_STATIC_DRAW);

    // Propriété - Position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(GLfloat)*6, NULL);
    // Propriété - Couleur
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(GLfloat)*6, (GLvoid*) (sizeof(GLfloat)*3));

    // Génération de l'Element Buffer Object (EBO)
    glGenBuffers(1, &mesh->elementBufferObject);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh->elementBufferObject);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, (2 * 3 * mesh->faceCount * sizeof(GLuint)), (const void*) (mesh->elementBufferData), GL_STATIC_DRAW);

    // Fin - Unbind & Disable
    glBindVertexArray(0);
    glDisableVertexAttribArray(0);
    glDisableVertexAttribArray(1);
}

void TextSpecification(GLuint *VAO, GLuint *VBO) {
    // GPU
    glGenVertexArrays(1, VAO);
    glBindVertexArray(*VAO);

    // Génération des Vertex Buffer Object (VBOs)
    glGenBuffers(1, VBO);
    glBindBuffer(GL_ARRAY_BUFFER, *VBO);
    glBufferData(GL_ARRAY_BUFFER, (6*4 * sizeof(float)), NULL, GL_DYNAMIC_DRAW);

    // Propriété - Position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4*sizeof(float), 0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    // Fin - Unbind & Disable
    glBindVertexArray(0);
}

void SetTileSpec(CrossyRoadGame *CRGame, int x, int y, int surface, int lawnColor, float scaleMult) {
    int tileType;

    switch (surface) {
        case LAWN:
            if (lawnColor != 0) {
                if (CRGame->m->surfaces[y-1] == LAWN && lawnColor%2 == 1) {
                    tileType = 12;
                } else {
                    tileType = 10;
                }
            } else {
                tileType = 10;
            }
            break;
        case ROAD:
            if (y > 0) {
                if (CRGame->m->surfaces[y-1] == ROAD && x%2 == 0) {
                    tileType = 16;
                } else {
                    tileType = 14;
                }
            } else {
                tileType = 14;
            }
            break;
        case RIVER:
            tileType = 18;
            break;
        case RAILS:
            if (x == (WIDTH/2 - 1)) {
                tileType = 22;
            } else {
                tileType = 20;
            }
            break;
        default:
            tileType = 35; // CECI EST TEMPORAIRE BIEN EVIDEMMENT !
            break;
    }

    if (x < (WIDTH-WIDTH_EXPLOITABLE)/2 || x >= WIDTH - ((WIDTH-WIDTH_EXPLOITABLE)/2)) {
        tileType++;
    }

    // On réinitialise les données du mesh
    glm_mat4_identity(CRGame->map3DTiles[y][x]->mTransformMatrix);
    mesh_specification_deletion(CRGame->map3DTiles[y][x]);

    // Mise en conformité des données
    loadObjDataIntoMesh(CRGame->allObjectsData, tileType, CRGame->map3DTiles[y][x]);
    MeshSpecification(CRGame->map3DTiles[y][x]);

    mesh_scale(CRGame->map3DTiles[y][x], scaleMult, scaleMult, scaleMult);
    mesh_translate(CRGame->map3DTiles[y][x], ((float) x)*9.0f, 0.0f, ((float) y)*-9.0f);
}

void SetObjSpec(CrossyRoadGame *CRGame, int y, float my_temp_mult) {
    for (int i = 0; i < CRGame->m->chunks[y]->objects->size; i++) {
        int objType = CRGame->m->chunks[y]->objects->types[i];
        // printf("OBJ | Type: %d | i: %d, y: %d, x: %f\n", objType, i, y, CRGame->m->chunks[y]->objects->positions[i]);
        if (objType >= 0) {
            // On réinitialise les données du mesh
            glm_mat4_identity(CRGame->currentObjects[y][i]->mTransformMatrix);
            mesh_specification_deletion(CRGame->currentObjects[y][i]);

            // Mise en conformité des données
            loadObjDataIntoMesh(CRGame->allObjectsData, objType, CRGame->currentObjects[y][i]);
            MeshSpecification(CRGame->currentObjects[y][i]);
            
            mesh_scale(CRGame->currentObjects[y][i], my_temp_mult, my_temp_mult, my_temp_mult);
            mesh_translate(CRGame->currentObjects[y][i], CRGame->m->chunks[y]->objects->positions[i]*9.0f, 0.0f, ((float) y)*-9.0f);
            
            // Offset supplémentaire pour centrer le train
            if (objType == 7) {
                mesh_translate(CRGame->currentObjects[y][i], len_movable(objType)/2.0f, 0.0f, -0.5f);
            }

            // Rotation et offset pour véhicules hors train
            if (0 <= objType && objType < 10) {
                int signOfVeloc = signOf(CRGame->m->chunks[y]->velocity);
                mesh_rotate(CRGame->currentObjects[y][i], glm_rad(signOfVeloc*90.0f), &yAxis);
                mesh_translate(CRGame->currentObjects[y][i], 0.0f, 0.0f, signOfVeloc*(len_movable(objType)));
            } else {
                mesh_translate(CRGame->currentObjects[y][i], 0.0f, 0.0f, (len_movable(objType)/2.0f));
            }
        }
    }
}

void SetPowerupSpec(CrossyRoadGame *CRGame, int y, float my_temp_mult) {
    for (int i = 0; i < CRGame->m->chunks[y]->powerups->size; i++) {
        int pwupType = CRGame->m->chunks[y]->powerups->types[i];
        // printf("PWUP | Type: %d | i: %d, y: %d, x: %f\n", pwupType, i, y, CRGame->m->chunks[y]->powerups->positions[i]);
        if (pwupType >= 0) { // On en a qu'un seul finalement donc bon...
            // On réinitialise les données du mesh
            glm_mat4_identity(CRGame->powerupsObj[y][i]->mTransformMatrix);
            mesh_specification_deletion(CRGame->powerupsObj[y][i]);

            // Mise en conformité des données
            loadObjDataIntoMesh(CRGame->allObjectsData, 34, CRGame->powerupsObj[y][i]);
            MeshSpecification(CRGame->powerupsObj[y][i]);
            
            mesh_scale(CRGame->powerupsObj[y][i], my_temp_mult, my_temp_mult, my_temp_mult);
            mesh_translate(CRGame->powerupsObj[y][i], (CRGame->m->chunks[y]->powerups->positions[i])*9.0f, 2.0f, ((float) y)*-9.0f);

            // Translation verticale additionnelle en fonction du type de sol (car différentes hauteurs)
            int surface = CRGame->m->surfaces[y];
            if (surface == LAWN || surface == RIVER) {
                mesh_translate(CRGame->powerupsObj[y][i], 0.0f, 1.0f, 0.0f);
            }
        }
    }
}

void MapSpecification(CrossyRoadGame *CRGame) {
    int lawnColor = 0;
    for (int y = 0; y < LENGTH; y++) {
        int surface = CRGame->m->surfaces[y];

        for (int x = 0; x < WIDTH; x++) {
            // Espace Tuile
            SetTileSpec(CRGame, x, y, surface, lawnColor, my_temp_mult);
        }

        // Espace Objet
        SetObjSpec(CRGame, y, my_temp_mult);

        // Espace Powerup
        SetPowerupSpec(CRGame, y, my_temp_mult);

        if (surface == LAWN) {
            lawnColor++;
        } else {
            lawnColor = 0;
        }
    }
}

void updateCubes_iaViewObj(CrossyRoadGame *CRGame, int *path, int pathLength) {
    // vec3 greenColor = {0.0f, 1.0f, 0.0f};
    // vec3 redColor = {1.0f, 0.0f, 0.0f};
    // vec3 color;

    // Protection anti-NULL
    if (path == NULL) {
        return;
    }
    
    coord playerCoordsCopy;
    playerCoordsCopy.x = CRGame->m->player.x;
    playerCoordsCopy.y = CRGame->m->player.y;
    coord* allIaCoords = directions_to_coords(CRGame->m, &playerCoordsCopy, path, pathLength);

    for (int i = 0; i < CRGame->iaViewMaxSeg; i++) {
        if (i < pathLength) {
            // De la couleur !
            // glm_vec3_lerpc(greenColor, redColor, (float)i / (float)path_length, color);
            mesh_specification_deletion(CRGame->iaViewObj[i]); // On supprime les anciens objets OpenGL

            // On recharge les bonnes données
            loadObjDataIntoMesh(CRGame->allExtraData, 2, CRGame->iaViewObj[i]);
            MeshSpecification(CRGame->iaViewObj[i]);

            // On réinitialise la position
            glm_mat4_identity(CRGame->iaViewObj[i]->mTransformMatrix);

            mesh_scale(CRGame->iaViewObj[i], my_temp_mult, my_temp_mult, my_temp_mult);
            mesh_translate(CRGame->iaViewObj[i], 9.0f*(allIaCoords[i].x)-0.5f, 0.0f, -9.0f*(allIaCoords[i].y)+0.5f);

            // printf("Cube %d | x: %f, y: %f\n", i, (allIaCoords[i].x), (allIaCoords[i].y));
            // Dernière chose, on dimensionne le cube en fonction de sa proximité avec la position initiale du poulet
            // float scale_coef = 3.0f * (1.0f + easeInOutBack((float)i / pathLength)); // On verra bien ce que ça donne
            // printf("Scale coef: %f | i: %f | EaseValue: %f\n", scale_coef, (float)i/pathLength, easeInOutBack((float)i/pathLength));

            // mesh_scale(CRGame->iaViewObj[i], scale_coef, scale_coef, scale_coef);
        } else {
            // On oublie leur existence
            CRGame->iaViewObj[i]->id = -1;
        }
    }

    // On a fini de l'utiliser donc on free
    free(allIaCoords);
}

void OneRollUpdate(CrossyRoadGame *CRGame) {
    //// D'abord on libère la mémoire qui va être oubliée lors du roulement
    for (int x = 0; x < WIDTH; x++) {
        destroy_mesh(CRGame->map3DTiles[0][x]);
        destroy_mesh(CRGame->currentObjects[0][x]);
        destroy_mesh(CRGame->powerupsObj[0][x]);
    }
    // Ne pas oublier les lignes en elles-mêmes (et oui...)
    free(CRGame->map3DTiles[0]);
    free(CRGame->currentObjects[0]);
    free(CRGame->powerupsObj[0]);

    //// Ensuite ROULEMENT !
    for (int y = 0; y < LENGTH-1; y++) {
        CRGame->map3DTiles[y] = CRGame->map3DTiles[y+1];
        CRGame->currentObjects[y] = CRGame->currentObjects[y+1];
        CRGame->powerupsObj[y] = CRGame->powerupsObj[y+1];
        for (int x = 0; x < WIDTH; x++) {
            mesh_translate(CRGame->map3DTiles[y][x], 0.0f, 0.0f, 9.0f);
        }

        for (int i = 0; i < CRGame->m->chunks[y]->objects->size; i++) {
             if (CRGame->currentObjects[y][i]->id < 10) {
                mesh_translate(CRGame->currentObjects[y][i], signOf(CRGame->m->chunks[y]->velocity)*-9.0f, 0.0f, 0.0f);
            } else {
                mesh_translate(CRGame->currentObjects[y][i], 0.0f, 0.0f, 9.0f);
            }
        }

        for (int i = 0; i < CRGame->m->chunks[y]->powerups->size; i++) {
            mesh_translate(CRGame->powerupsObj[y][i], 0.0f, 0.0f, 9.0f);
        }
    }

    // Roulement des cubes de l'IA
    for (int i = 0; i < CRGame->iaViewMaxSeg; i++) {
        mesh_translate(CRGame->iaViewObj[i], 0.0f, 0.0f, 9.0f);
    }

    //// Maintenant, complétons avec une nouvelle ligne
    CRGame->map3DTiles[LENGTH-1] = (Mesh3D**) malloc(WIDTH * sizeof(Mesh3D*));
    CRGame->currentObjects[LENGTH-1] = (Mesh3D**) malloc(WIDTH * sizeof(Mesh3D*));
    CRGame->powerupsObj[LENGTH-1] = (Mesh3D**) malloc(WIDTH * sizeof(Mesh3D*));

    // Détermination du lawnColor
    int lawnColor = 0;
    int newSurface = CRGame->m->surfaces[LENGTH-1];
    if (newSurface == LAWN) {
        for (int y = 0; y < LENGTH-1; y++) {
            if (CRGame->m->surfaces[y] == LAWN) {
                lawnColor++;
            } else {
                lawnColor = 0;
            }
        }
    }

    // Remplissage de cette nouvelle ligne et mise en place pour envoi vers GPU
    for (int x = 0; x < WIDTH; x++) {
        CRGame->map3DTiles[LENGTH-1][x] = create_mesh();
        SetTileSpec(CRGame, x, LENGTH-1, newSurface, lawnColor, my_temp_mult);
        set_mesh_pipeline(CRGame->map3DTiles[LENGTH-1][x], gApp->mainShader->ID);

        CRGame->currentObjects[LENGTH-1][x] = create_mesh();
        
        CRGame->powerupsObj[LENGTH-1][x] = create_mesh();
    }

    SetObjSpec(CRGame, LENGTH-1, my_temp_mult);
    for (int i = 0; i < CRGame->m->chunks[LENGTH-1]->objects->size; i++) {
        set_mesh_pipeline(CRGame->currentObjects[LENGTH-1][i], gApp->mainShader->ID);
    }

    SetPowerupSpec(CRGame, LENGTH-1, my_temp_mult);
    for (int i = 0; i < CRGame->m->chunks[LENGTH-1]->powerups->size; i++) {
        set_mesh_pipeline(CRGame->powerupsObj[LENGTH-1][i], gApp->mainShader->ID);
    }

    // Finissons avec le déplacement du joueur avec la map
    vec3 translPlayer = {0.0f, 0.0f, -9.0f*2.0f};
    glm_vec3_rotate(translPlayer, glm_rad(CRGame->lastFacedDir*90.0f), yAxis);
    mesh_translate(CRGame->playerModel, translPlayer[0], translPlayer[1], translPlayer[2]);
}

void Update3DObj(CrossyRoadGame *CRGame, float scaleMult, bool *alarmStatus) {
    //// Mise à jour du signal d'alarme qui annonce le train
    for (int y = 0; y < LENGTH; y++) {
        if (CRGame->m->surfaces[y] == RAILS) {
            Mesh3D *trainSignal = CRGame->map3DTiles[y][(WIDTH/2 - 1)];
            if (alarmStatus[y]) {
                if (trainSignal->id != 23) {
                    mesh_specification_deletion(trainSignal);
                    loadObjDataIntoMesh(CRGame->allObjectsData, 23, trainSignal);
                    MeshSpecification(trainSignal);
                }
            } else {
                if (trainSignal->id != 22) {
                    mesh_specification_deletion(trainSignal);
                    loadObjDataIntoMesh(CRGame->allObjectsData, 22, trainSignal);
                    MeshSpecification(trainSignal);
                }
            }
        }
    }

    //// Mise à jour des objets mouvants (Véhicules, troncs, ...) ////
    int objId, signOfVeloc;
    for (int y = 0; y < LENGTH; y++) {
        // Si on a une voiture alors attention la translation ne se fait pas sur le même axe
        signOfVeloc = signOf(CRGame->m->chunks[y]->velocity);
        for (int i = 0; i < CRGame->m->chunks[y]->objects->size; i++) {
            objId = CRGame->currentObjects[y][i]->id;

            // Réinitialisation des transformations du modèle
            glm_mat4_identity(CRGame->currentObjects[y][i]->mTransformMatrix);

            // Il est l'heure de replacer l'objet
            mesh_scale(CRGame->currentObjects[y][i], scaleMult, scaleMult, scaleMult);
            mesh_translate(CRGame->currentObjects[y][i], 9.0f*CRGame->m->chunks[y]->objects->positions[i], 0.0f, ((float) y)*-9.0f);
            
            // Offset supplémentaire pour centrer le train
            if (objId == 7) {
                mesh_translate(CRGame->currentObjects[y][i], 0.0f, 0.0f, -0.5f);
            }

            // Rotation et offset pour véhicules hors train
            if (0 <= objId && objId < 10) {
                mesh_rotate(CRGame->currentObjects[y][i], glm_rad(signOfVeloc*90.0f), &yAxis);
                mesh_translate(CRGame->currentObjects[y][i], 0.0f, 0.0f, 9.0f*signOfVeloc*(len_movable(objId)/2.0f));
            } else if (24 <= objId && objId <= 26) {
                mesh_translate(CRGame->currentObjects[y][i], 9.0f*(len_movable(objId)/2.0f), 0.0f, 0.0f);
            } else if (objId == 27) {
                mesh_translate(CRGame->currentObjects[y][i], -1.5f, 0.0f, 0.0f);
            }
        }

        // Mise à jour des powerups (Pièces)
        for (int i = 0; i < CRGame->m->chunks[y]->powerups->size; i++) {
            // Réinitialisation des transformations du modèle
            glm_mat4_identity(CRGame->powerupsObj[y][i]->mTransformMatrix);

            // Il est l'heure de replacer le powerup
            mesh_scale(CRGame->powerupsObj[y][i], scaleMult, scaleMult, scaleMult);
            mesh_translate(CRGame->powerupsObj[y][i], 9.0f*CRGame->m->chunks[y]->powerups->positions[i], 2.0f, ((float) y)*-9.0f);
            
            // Translation verticale additionnelle en fonction du type de sol (car différentes hauteurs)
            int surface = CRGame->m->surfaces[y];
            if (surface == LAWN || surface == RIVER) {
                mesh_translate(CRGame->powerupsObj[y][i], 0.0f, 1.0f, 0.0f);
            }
            if (surface == RIVER && CRGame->m->chunks[y]->velocity != 0) {
                mesh_translate(CRGame->powerupsObj[y][i], 4.5f, 0.0f, 0.0f);
            }
        }
    }

    //// Mise à jour du modèle du joueur ////
    // Réinitialisation des transformations du modèle
    glm_mat4_identity(CRGame->playerModel->mTransformMatrix);

    // Replaçons !
    mesh_scale(CRGame->playerModel, scaleMult*chicken_scale_mult, scaleMult*chicken_scale_mult, scaleMult*chicken_scale_mult);
    mesh_translate(CRGame->playerModel, ((float) CRGame->m->player.x)*9.0f/chicken_scale_mult, 6.0f, ((float) CRGame->m->player.y)*-9.0f/chicken_scale_mult);
    mesh_rotate(CRGame->playerModel, glm_rad((SUD - CRGame->lastFacedDir)*90.0f), &yAxis);

    //// Mise à jour du modèle de l'aigle ////
    // Réinitialisation des transformations du modèle
    glm_mat4_identity(CRGame->eagleModel->mTransformMatrix);

    // Replaçons !
    mesh_scale(CRGame->eagleModel, scaleMult, scaleMult, scaleMult);
    mesh_translate(CRGame->eagleModel, ((float) CRGame->m->player.x)*9.0f, 10.0f, ((float) LENGTH)*-9.0f);

    // On free les statuts d'alarme sinon bazar !
    free(alarmStatus);
}

void MeshDraw(Mesh3D *mesh) {
    // Protection anti-NULL
    if (mesh == NULL) {
        return;
    }
    
    // Protection anti-vide de données
    if (mesh->id == -1) {
        return;
    }

    glUseProgram(mesh->meshPipeline);

    // Donne une "location" pour la matrice du modèle
    GLint modelMatrixLocation = FindUniformLocation(gApp->mainShader, "u_ModelMatrix");
    glUniformMatrix4fv(modelMatrixLocation, 1, GL_FALSE, &mesh->mTransformMatrix[0][0]);

    // Mise en place de la caméra
    mat4 mView;
    getViewMatrix(gApp->cam, &mView);

    // Donne une "location" pour la matrice de vue caméra
    GLint viewMatrixLocation = FindUniformLocation(gApp->mainShader, "u_ViewMatrix");
    glUniformMatrix4fv(viewMatrixLocation, 1, GL_FALSE, &mView[0][0]);

    // ProjectionMatrix - Ici, on a une Perspective
    mat4 mPerspective;
    getProjectionMatrix(gApp->cam, &mPerspective);

    // Donne une "location" pour la matrice de projection
    GLint projectionMatrixLocation = FindUniformLocation(gApp->mainShader, "u_Projection");
    glUniformMatrix4fv(projectionMatrixLocation, 1, GL_FALSE, &mPerspective[0][0]);
    
    /// On sépare du code précédent ///
    glBindVertexArray(mesh->vertexArrayObject);

    // Rendu graphique des Elements (EBO)
    glDrawElements(GL_TRIANGLES, 6*mesh->faceCount, GL_UNSIGNED_INT, 0);

    // Afin d'arrêter d'utiliser la graphicPipeline actuelle 
    glUseProgram(0);
}

void RenderText(Shader *s, Character **font, char *text, float x, float y, float scale, vec3 *color) {
    // Activation du rendu texte
    UseShader(s);

    // Donne une "location" pour la matrice de projection
    GLint textProjMatrixLocation = FindUniformLocation(s, "u_TextProjection");
    glUniformMatrix4fv(textProjMatrixLocation, 1, GL_FALSE, &u_textProj[0][0]);

    GLint textColorLocation = FindUniformLocation(s, "textColor");
    glUniform3f(textColorLocation, (*color)[0], (*color)[1], (*color)[2]);
    glActiveTexture(GL_TEXTURE0);
    glBindVertexArray(VAOText);

    GLint sampledLocation = FindUniformLocation(s, "text");
    glUniform1i(sampledLocation, 0);

    // Itération sur tous les caractères
    while (*text != '\0') {
        Character *ch = font[(int) *text];

        float xpos = x + ch->Bearing[0] * scale;
        float ypos = y - (ch->Size[1] - ch->Bearing[1]) * scale;

        float w = ch->Size[0] * scale;
        float h = ch->Size[1] * scale;

        // Mise à jour du VBO
        float vertices[6][4] = {
            {  xpos, ypos+h, 0.0f, 0.0f},
            {  xpos,   ypos, 0.0f, 1.0f},
            {xpos+w,   ypos, 1.0f, 1.0f},

            {  xpos, ypos+h, 0.0f, 0.0f},
            {xpos+w,   ypos, 1.0f, 1.0f},
            {xpos+w, ypos+h, 1.0f, 0.0f}
        };

        // Rendu du texte sur un quad
        glBindTexture(GL_TEXTURE_2D, ch->TextureID);

        // Mise à jour du contenu du VBO
        glBindBuffer(GL_ARRAY_BUFFER, VBOText);
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
        glBindBuffer(GL_ARRAY_BUFFER, 0);

        // Rendu quad
        glDrawArrays(GL_TRIANGLES, 0, 6);

        // Déplacement du curseur pour le prochain glyph
        x += (ch->Advance >> 6) * scale;

        // On déplace sinon bah ça loop infini
        text++;
    }

    // Déconnexion
    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
}

void CreateGraphicsPipeline(App *app) {
    const char *vertexShaderSource = LoadShaderAsString("shaders/shader.vs");
    const char *fragmentShaderSource = LoadShaderAsString("shaders/shader.fs");

    CreateShaderProgram(app->mainShader, vertexShaderSource, fragmentShaderSource);

    free((void *) vertexShaderSource); // (void *) pour retirer un warning
    free((void *) fragmentShaderSource);
}

void CreateTextGraphicsPipeline(App *app) {
    const char *vertexShaderSource = LoadShaderAsString("shaders/shaderText.vs");
    const char *fragmentShaderSource = LoadShaderAsString("shaders/shaderText.fs");

    CreateShaderProgram(app->textShader, vertexShaderSource, fragmentShaderSource);

    free((void *) vertexShaderSource); // (void *) pour retirer un warning
    free((void *) fragmentShaderSource);
}

void SetMeshesPipeline(CrossyRoadGame *CRGame) {
    set_mesh_pipeline(CRGame->playerModel, gApp->mainShader->ID);
    set_mesh_pipeline(CRGame->eagleModel, gApp->mainShader->ID);
    set_mesh_pipeline(gMeshLogo, gApp->mainShader->ID);
    set_mesh_pipeline(gMeshPlay, gApp->mainShader->ID);
    set_mesh_pipeline(gMeshHighScoreLogo, gApp->mainShader->ID);
    set_mesh_pipeline(gMeshTotCoinsLogo, gApp->mainShader->ID);
    for (int y = 0; y < LENGTH; y++) {
        for (int x = 0; x < WIDTH; x++) {
            set_mesh_pipeline(CRGame->map3DTiles[y][x], gApp->mainShader->ID);
            set_mesh_pipeline(CRGame->currentObjects[y][x], gApp->mainShader->ID);
            set_mesh_pipeline(CRGame->powerupsObj[y][x], gApp->mainShader->ID);
        }
    }

    for (int i = 0; i < CRGame->iaViewMaxSeg; i++) {
        set_mesh_pipeline(CRGame->iaViewObj[i], gApp->mainShader->ID);
    }
}

void resetPlayerAnim(CrossyRoadGame *CRGame) {
    CRGame->animID = -1;
    CRGame->t_anim = 0.0f;
}

void startPlayerAnim(CrossyRoadGame *CRGame, int animID, int move, int resMove) {
    // Do the thing !
    CRGame->savedAnimFacedDir = CRGame->lastFacedDir;
    CRGame->lastFacedDir = move;
    CRGame->savedResMove = resMove;

    // Reset et set
    resetPlayerAnim(CRGame);

    // Set the animation ID
    CRGame->animID = animID;
}

void playerAnimations(int currentGameState, int move, float dt) {
    if (currentGameState == PLAY) {
        // Animations de déplacement
        switch (CRGame->animID) {
        case -1:
            // Pas d'animation
            break;
        case ROTATION:
            CRGame->t_anim += (dt/0.025f); // 0.025s d'animation

            if (CRGame->savedResMove == 1) {
                mesh_translate(CRGame->playerModel, 0.0f, 0.0f, -9.0f*2.0f); // Retour en arrière
            }
            mesh_rotate(CRGame->playerModel, (1.0f-CRGame->t_anim)*glm_rad((CRGame->lastFacedDir - CRGame->savedAnimFacedDir)*90.0f), &yAxis); // On retourne en arrière juste un peu (Pas c'est l'animation)
            break;
        case JUMP_AHEAD:
            CRGame->t_anim += (dt/0.075f); // 0.075s d'animation

            mesh_translate(CRGame->playerModel, 0.0f, 4.5f*(-4.0f*CRGame->t_anim*(CRGame->t_anim-1.0f)), (1.0f-CRGame->t_anim)*(-9.0f*2.0f)); // Move back if we moved
            break;
        default:
            break;
        }

        // On termine l'animation
        if (CRGame->t_anim >= 1.0f) {
            switch (CRGame->animID) {
            case ROTATION:
                if (CRGame->savedResMove == 1) {
                    CRGame->animID = JUMP_AHEAD;
                } else {
                    resetPlayerAnim(CRGame);
                }
                break;
            default:
                resetPlayerAnim(CRGame);
                break;
            }

            CRGame->t_anim = 0.0f;
        }
    } else if (currentGameState == GAMEOVER) {
        // Animation de mort
        int yPlayer = (int) CRGame->m->player.y;

        int riverDeathCond0 = ((move == OUEST || move == EST) && CRGame->m->surfaces[yPlayer] == RIVER);
        int riverDeathCond1 = (move == NORD && CRGame->m->surfaces[yPlayer+1] == RIVER);
        int riverDeathCond2 = (move == SUD && CRGame->m->surfaces[yPlayer-1] == RIVER);

        if ((move == ATTENDRE || move == OUEST || move == EST) && CRGame->m->surfaces[yPlayer] != RIVER) {
            // Squish! (Déso le poulet)
            mesh_scale(CRGame->playerModel, 1.0f, 0.01f, 1.0f);
        } else if (riverDeathCond0 || riverDeathCond1 || riverDeathCond2) {
            // Plouf !
            if (CRGame->animID == PLOUF) {
                CRGame->t_anim += (dt/0.5f); // 0.5s d'animation

                mesh_translate(CRGame->playerModel, 0.0f, 4.5f*(-4.0f*2.0f*CRGame->t_anim*(2.0f*CRGame->t_anim-1.0f)), 1.5f*CRGame->t_anim*(9.0f*2.0f));

                // On termine l'animation
                if (CRGame->t_anim >= 1.0f) {
                    resetPlayerAnim(CRGame);
                }
            } else {
                mesh_translate(CRGame->playerModel, 100000.0f, 100000.0f, 100000.0f); // On place loin ce p'tit poulet
            }
        } else if (move == NORD || move == SUD) {
            if (!(move == SUD && yPlayer == 2.0f)) {
                // SPLAF! (Un impact? Carglass répare, Carglass remplace)
                if (move == NORD) {
                    CRGame->deathOffset -= CRGame->m->chunks[yPlayer+1]->velocity*dt*18.0f;
                } else if (move == SUD) {
                    CRGame->deathOffset += CRGame->m->chunks[yPlayer-1]->velocity*dt*18.0f;
                }

                // C'est très embêtant - J'ai pas le vision et pourtant je dois déterminer ce qui tue le poulet
                if (CRGame->m->surfaces[yPlayer] == RIVER) {
                    if (move == NORD) {
                        CRGame->deathOffset += CRGame->m->chunks[yPlayer]->velocity*dt*18.0f;
                    } else {
                        CRGame->deathOffset -= CRGame->m->chunks[yPlayer]->velocity*dt*18.0f;
                    }
                }

                mesh_translate(CRGame->playerModel, CRGame->deathOffset, 0.0f, 9.0f);
                mesh_scale(CRGame->playerModel, 1.0f, 1.0f, 0.01f);
            } else {
                // L'aigle doit venir !
                if (CRGame->animID == MORT_AIGLE) {
                    CRGame->t_anim += (dt/0.75f); // 0.75s d'animation

                    mesh_translate(CRGame->eagleModel, 0.0f, 10.0f*(4.0f*CRGame->t_anim*(CRGame->t_anim-1.0f)), CRGame->t_anim*LENGTH*9.0f);
                    mesh_scale(CRGame->eagleModel, 1.5f, 1.5f, 1.5f);

                    if (CRGame->t_anim >= 0.9f) {
                        mesh_translate(CRGame->playerModel, 100000.0f, 100000.0f, 100000.0f);
                    }

                    // On termine l'animation
                    if (CRGame->t_anim >= 1.0f) {
                        resetPlayerAnim(CRGame);
                    }
                } else {
                    mesh_translate(CRGame->playerModel, 100000.0f, 100000.0f, 100000.0f); // On place loin ce p'tit poulet
                }
            }
        }
    }
}

void soundMaster(CrossyRoadGame *CRGame, int move, int resMove) {
    int randOffset;
    int randChance;
    int xPlayer = (int) CRGame->m->player.x;
    int yPlayer = (int) CRGame->m->player.y;
    if (move != ATTENDRE && resMove == 1) {
        // Elements statiques
        for (int i = 0; i < CRGame->m->chunks[yPlayer]->objects->size; i++) {
            if ((int) CRGame->m->chunks[yPlayer]->objects->positions[i] == xPlayer) {
                if (CRGame->m->chunks[yPlayer]->objects->types[i] == 27) {
                    // Nénuphar
                    randOffset = (rand() % 2);
                    play_sound(CRGame->allSoundsInst[1+randOffset]);
                }
            }
        }

        // Elements dynamiques
        if (CRGame->m->surfaces[yPlayer] == RIVER && CRGame->m->chunks[yPlayer]->velocity != 0) {
            // Troncs
            randOffset = (rand() % 6);
            play_sound(CRGame->allSoundsInst[5+randOffset]);
        }
    } else if (move == ATTENDRE && resMove == 1) {
        randChance = (rand() % 300);
        if (randChance == 0) {
            // Poule qui patiente
            randOffset = (rand() % 6);
            play_sound(CRGame->allSoundsInst[25+randOffset]);
        }

        randChance = (rand() % 200);
        if (CRGame->m->surfaces[yPlayer] == ROAD && randChance == 0) {
            // Klaxons
            randOffset = (rand() % 2);
            play_sound(CRGame->allSoundsInst[35+randOffset]);
        }
    }

    /* Pour les véhicules et autres éléments sonores pouvant être entendus à distance
    Il faudra utiliser une fonction inverse - JE ME COMPRENDS parce que je vois ce que j'ai à utiliser */
}

void CR_Rendering(CrossyRoadGame *CRGame, int gameState, int camMovingDown) {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glEnable(GL_MULTISAMPLE);

    glViewport(0, 0, gApp->scrWidth, gApp->scrHeight);
    glClearColor(0.5f, 0.25f, 1.0f, 1.0f);

    glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT); // Réinitialisation écran

    //// Dessin du personnage (Le p'tit poulet)
    MeshDraw(CRGame->playerModel);
    if (gameState == MENU) {
        MeshDraw(gMeshLogo);
        MeshDraw(gMeshPlay);
        MeshDraw(gMeshHighScoreLogo);
        MeshDraw(gMeshTotCoinsLogo);
    } else if (gameState == GAMEOVER) {
        MeshDraw(CRGame->eagleModel);
    }

    //// Dessin des tuiles de la map, des objets et des powerups
    for (int y = 0; y < LENGTH; y++) {
        for (int x = 0; x < WIDTH; x++) {
            MeshDraw(CRGame->map3DTiles[y][x]);
        }

        for (int i = 0; i < CRGame->m->chunks[y]->objects->size; i++) {
            if (CRGame->currentObjects[y][i] != NULL) {
                MeshDraw(CRGame->currentObjects[y][i]);
            }
        }

        for (int i = 0; i < CRGame->m->chunks[y]->powerups->size; i++) {
            // Ne dessine la pièce que si elle n'a pas été ramassée (type != 0)
            if (CRGame->powerupsObj[y][i] != NULL && CRGame->m->chunks[y]->powerups->types[i] != 0) {
                MeshDraw(CRGame->powerupsObj[y][i]);
            }
        }
    }

    //// Affichage de la vue IA ////
    if (isIA_ViewActive && !isPlayerHuman) {
        int remaining_length = path_length - path_index;
        for (int i = 0; i < remaining_length; i++) {
             // On vérifie au cas où et on affiche le cube correspondant
            if (i < CRGame->iaViewMaxSeg) {
                MeshDraw(CRGame->iaViewObj[i]);
            }
        }
    }

    //// Affichage du texte ////
    // Options OpenGL pour ajout du texte
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    vec3 textYellowColor = {1.0f, 1.0f, 0.0f};
    vec3 textWhiteColor = {1.0f, 1.0f, 1.0f};
    vec3 textBlackColor = {0.0f, 0.0f, 0.0f};
    vec3 textRedColor = {1.0f, 0.0f, 0.0f};
    char scoreText[30]; // Attention au dépassement (ça n'arrive pas j'espère)
    char coinsText[30]; // Attention au dépassement (ça n'arrive pas j'espère)
    if (gameState == PLAY) {
        sprintf(scoreText, "Score : %d", CRGame->m->score);
        sprintf(coinsText, "%d Coins", CRGame->m->argent);
        RenderText(gApp->textShader, Energy_Font, scoreText, 15.0f, gApp->scrHeight-50.0f, 1.0f, &textWhiteColor);
        RenderText(gApp->textShader, Energy_Font, coinsText, gApp->scrWidth-15.0f-GetTextRenderWidth(Energy_Font, coinsText, 1.0f), gApp->scrHeight-50.0f, 1.0f, &textYellowColor);
        // C'est un peu dégueu mais on verra plus tard
        // (gApp->scrWidth - GetTextRenderWidth(Characters, scoreText, 1.0f))/2.0f

        if (isIA_ViewActive) {
            char *text = "IA VIEW";
            RenderText(gApp->textShader, Energy_Font, text, (gApp->scrWidth - GetTextRenderWidth(Energy_Font, text, 1.25f))/2.0f, gApp->scrHeight-60.0f, 1.25f, &textRedColor);
        }
    } else if (gameState == MENU && !camMovingDown) {
        sprintf(scoreText, "%d", meilleur_score(db));
        sprintf(coinsText, "%d", argent_joueur(db));
        RenderText(gApp->textShader, BackTo1982_Font, scoreText, (0.2125f*gApp->scrWidth-GetTextRenderWidth(BackTo1982_Font, scoreText, 1.0f))/2.0f, 50.0f, 1.0f, &textWhiteColor);
        RenderText(gApp->textShader, BackTo1982_Font, coinsText, (1.7875f*gApp->scrWidth-GetTextRenderWidth(BackTo1982_Font, coinsText, 1.0f))/2.0f, 50.0f, 1.0f, &textYellowColor);
    } else if (gameState == GAMEOVER) {
        char *text = "Game Over !";
        RenderText(gApp->textShader, BackTo1982_Font, text, (gApp->scrWidth - GetTextRenderWidth(BackTo1982_Font, text, 1.25f))/2.0f, gApp->scrHeight-85.0f, 1.25f, &textRedColor);
        char *text2 = "Appuyez sur R pour rejouer !";
        RenderText(gApp->textShader, BackTo1982_Font, text2, (gApp->scrWidth - GetTextRenderWidth(BackTo1982_Font, text2, 1.0f))/2.0f, 50.0f, 1.0f, &textBlackColor);
    }

    // Mute ou pas?
    int volume = Mix_MasterVolume(-1);
    if (volume == 0 && gameState != MENU) {
        char *text = "MUTE";
        RenderText(gApp->textShader, Energy_Font, text, (gApp->scrWidth - GetTextRenderWidth(Energy_Font, text, 1.0f))-15.0f, 100.0f, 1.0f, &textRedColor);
    }

    // Mise à jour de l'écran
    SDL_GL_SwapWindow(gApp->window);
}

void CleanUp(void) {
    // Suppression de la liste des caractères (Rendu Texte)
    free_Characters(Energy_Font);
    free_Characters(BackTo1982_Font);

    // Suppression de la vision IA
    free_iaViewObj(CRGame);

    // Suppression de notre application
    destroy_Application(gApp);

    // Supression des objects d'OpenGL
    destroy_mesh(gMeshLogo);
    destroy_mesh(gMeshPlay);
    destroy_mesh(gMeshHighScoreLogo);
    destroy_mesh(gMeshTotCoinsLogo);

    // Suppression de la structure de jeu
    destroy_CrossyRoadGame(CRGame);

    // Extinction de la connexion avec la db
    fermer_connection(db);

    // SDL Quit - Dernière chose à faire
    SDL_Quit();
}

void resetCRGame(CrossyRoadGame *CRGame) {
    // On libère la map
    free_map(CRGame->m);

    // On réalloue une nouvelle map
    CRGame->m = init_map();

    // On réinitialise TOUS les objets
    // Map
    for (int y = 0; y < LENGTH; y++) {
        for (int x = 0; x < WIDTH; x++) {
            destroy_mesh(CRGame->map3DTiles[y][x]);
            CRGame->map3DTiles[y][x] = create_mesh();
            set_mesh_pipeline(CRGame->map3DTiles[y][x], gApp->mainShader->ID);
        }
    }

    // Objets de la map
    for (int y = 0; y < LENGTH; y++) {
        for (int x = 0; x < WIDTH; x++) {
            destroy_mesh(CRGame->currentObjects[y][x]);
            CRGame->currentObjects[y][x] = create_mesh();
            set_mesh_pipeline(CRGame->currentObjects[y][x], gApp->mainShader->ID);
        }
    }

    // Powerups de la map
    for (int y = 0; y < LENGTH; y++) {
        for (int x = 0; x < WIDTH; x++) {
            destroy_mesh(CRGame->powerupsObj[y][x]);
            CRGame->powerupsObj[y][x] = create_mesh();
            set_mesh_pipeline(CRGame->powerupsObj[y][x], gApp->mainShader->ID);
        }
    }

    // Spécification
    MapSpecification(CRGame);

    // Initialisation d'une partie
    CRGame->lastFacedDir = SUD;
    CRGame->savedAnimFacedDir = SUD;

    // Reset Animations
    resetPlayerAnim(CRGame);
    CRGame->savedResMove = 0;
    CRGame->deathOffset = 0.0f;

    // Reset de l'IA
    isPlayerHuman = 1;

    // Reset des variables temporelles
    CRGame->time = get_time();
    CRGame->dt = 0.0f;

    // Réinitialisation terminée, on peut rejouer
    CRGame->gameState = PLAY;
}

//// Inputs - Human player or AI ////
int playerInput(void) {
    static int mouseX = 1280/2;
    static int mouseY = 720/2;
    SDL_Event event;
    int volume;

    if (SDL_PollEvent(&event)) {
        switch (event.type) {
        case SDL_QUIT:
            gApp->running = 0;
            break;
        case SDL_MOUSEMOTION:
            mouseX += event.motion.xrel;
            mouseY += event.motion.yrel;
            // mouseLook(gApp->cam, mouseX, mouseY);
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
                case SDLK_c:
                    camStyle = (camStyle+1)%nbCamStyles;
                    break;
                case SDLK_z:
                    return NORD;
                    break;
                case SDLK_q:
                    return OUEST;
                    break;
                case SDLK_s:
                    return SUD;
                    break;
                case SDLK_d:
                    return EST;
                    break;
                case SDLK_i:
                    if (!isPlayerHuman) {
                        // On réinitialise l'IA
                        path_index = 0;
                        path_length = 0;
                    }
                    isPlayerHuman = (!isPlayerHuman);
                    break;
                case SDLK_m:
                    volume = Mix_MasterVolume(-1);
                    if (volume == 0) {
                        Mix_MasterVolume(MIX_MAX_VOLUME);
                    } else {
                        Mix_MasterVolume(0);
                    }
                    break;
                }
                break;
            //}
            
        /// Gestion des autres événements ///
        default:
            return ATTENDRE;
            break;
        }
    }

    return ATTENDRE;
}

//// Main ////
int main(void) {
    /// Démarrage de l'application ///
    gApp = create_Application(1280, 720);

    /// Initialisation SDL, OpenGL et autres ///
    InitializeProgram(gApp);

    /// VertexSpecification ///
    MeshSpecification(CRGame->playerModel);
    mesh_scale(CRGame->playerModel, my_temp_mult*chicken_scale_mult, my_temp_mult*chicken_scale_mult, my_temp_mult*chicken_scale_mult);
    mesh_translate(CRGame->playerModel, ((float) CRGame->m->player.x)*9.0f/chicken_scale_mult, 6.0f, ((float) CRGame->m->player.y)*-9.0f/chicken_scale_mult);

    MeshSpecification(CRGame->eagleModel);
    mesh_scale(CRGame->eagleModel, my_temp_mult, my_temp_mult, my_temp_mult);
    mesh_translate(CRGame->eagleModel, ((float) CRGame->m->player.x)*9.0f, 10.0f, (float) LENGTH *-9.0f);

    loadObjDataIntoMesh(CRGame->allExtraData, 0, gMeshLogo);
    MeshSpecification(gMeshLogo);
    loadObjDataIntoMesh(CRGame->allExtraData, 1, gMeshPlay);
    MeshSpecification(gMeshPlay);
    loadObjDataIntoMesh(CRGame->allExtraData, 3, gMeshHighScoreLogo);
    MeshSpecification(gMeshHighScoreLogo);
    loadObjDataIntoMesh(CRGame->allExtraData, 4, gMeshTotCoinsLogo);
    MeshSpecification(gMeshTotCoinsLogo);

    /// TextSpecification ///
    TextSpecification(&VAOText, &VBOText);

    /// MapSpecification ///
    MapSpecification(CRGame);

    /// CreateGraphicsPipeline ///
    CreateGraphicsPipeline(gApp);
    CreateTextGraphicsPipeline(gApp);

    /// Lien meshes et pipeline ///
    SetMeshesPipeline(CRGame);

    /// Boucle d'événement ///
    // Blocage de la souris
    // SDL_WarpMouseInWindow(gApp->window, gApp->scrWidth/2, gApp->scrHeight/2);
    // SDL_SetRelativeMouseMode(SDL_TRUE);

    float now;
    CRGame->time = get_time();
    CRGame->dt = 0.0f;

    float time_beacon = CRGame->time;
    float ia_dt = 0.0f;
    float computer_dt = 0.0f;
    coord *ia_coords = NULL;

    int move = ATTENDRE;
    int resMove = 0;
    int rollLink = 0;
    int coinCollected = 0;

    // Partie animation logo //
    float rotAngleLogo = 0.0f;

    int camMovingDown = 0;
    float camAnim_t = 0.0f;
    float f_camAnim = 0.0f;

    // Statut du jeu
    int gameState;

    while (gApp->running) {
        // Si on n'est pas en plein jeu alors on récupère ici les inputs client
        SDL_Event event;
        int volume;
        gameState = CRGame->gameState;
        if ((gameState == MENU || gameState == GAMEOVER) || (gameState == PLAY && !isPlayerHuman)) {
            if (SDL_PollEvent(&event)) {
                switch (event.type) {
                case SDL_QUIT:
                    gApp->running = 0;
                    break;
                case SDL_KEYDOWN:
                    switch (event.key.keysym.sym) {
                    case SDLK_SPACE:
                        if (gameState == MENU) {
                            camMovingDown = 1;
                        }
                        break;
                    case SDLK_r:
                        // /!\ Dans le futur := Touche pour rejouer 
                        if (gameState == GAMEOVER) {
                            resetCRGame(CRGame);
                        }
                        break;
                    case SDLK_x:
                        gApp->running = 0;
                        break;
                    case SDLK_v:
                        isIA_ViewActive = (!isIA_ViewActive);
                        break;
                    case SDLK_c:
                        camStyle = (camStyle+1)%nbCamStyles;
                        break;
                    case SDLK_m:
                        volume = Mix_MasterVolume(-1);
                        if (volume == 0) {
                            Mix_MasterVolume(MIX_MAX_VOLUME);
                        } else {
                            Mix_MasterVolume(0);
                        }
                        break;
                    case SDLK_i:
                        if (!isPlayerHuman) {
                            // On réinitialise l'IA
                            path_index = 0;
                            path_length = 0;
                        }
                        isPlayerHuman = (!isPlayerHuman);
                        break;
                    }
                    break;

                default:
                    break;
                }
            }
        }

        // On effectue une action en fonction du gameState
        if (gameState == MENU) {
            if (!hasIntroMusicStarted) {
                hasIntroMusicStarted = 1;
                introMusicID = (13+(rand() % 10));
                play_sound(CRGame->allSoundsInst[introMusicID]);
            }

            glm_mat4_identity(gMeshLogo->mTransformMatrix);

            mesh_translate(gMeshLogo, (START.x)*9.0f*my_temp_mult, 45.0f, 5.0f*-9.0f*my_temp_mult);
            mesh_rotate(gMeshLogo, glm_rad(180.0f), &yAxis);

            mesh_translate(gMeshLogo, 0.0f, 2.0*sinf(2.0f*CRGame->time), 0.0f);
            rotAngleLogo += glm_rad(0.75f);
            mesh_rotate(gMeshLogo, rotAngleLogo, &yAxis);

            // Logo PLAY
            glm_mat4_identity(gMeshPlay->mTransformMatrix);

            mesh_translate(gMeshPlay, (START.x)*9.0f*my_temp_mult, 30.0f, 5.0f*-9.0f*my_temp_mult);

            mesh_translate(gMeshPlay, 0.0f, 0.25f*sinf(3.0f*CRGame->time), 0.0f);
            mesh_rotate(gMeshPlay, sinf(CRGame->time)*glm_rad(25.0f), &yAxis);
            mesh_scale(gMeshPlay, 0.5f, 0.5f, 0.5f);

            // Logo High Score
            glm_mat4_identity(gMeshHighScoreLogo->mTransformMatrix);

            mesh_translate(gMeshHighScoreLogo, (START.x-35.0f)*9.0f*my_temp_mult, 30.0f, 5.0f*-9.0f*my_temp_mult);

            mesh_translate(gMeshHighScoreLogo, 0.0f, 0.25f*sinf(3.0f*CRGame->time), 0.0f);
            mesh_rotate(gMeshHighScoreLogo, sinf(0.5f*CRGame->time)*glm_rad(17.5f), &yAxis);
            mesh_scale(gMeshHighScoreLogo, 0.5f, 0.5f, 0.5f);

            // Logo Max Coins Score
            glm_mat4_identity(gMeshTotCoinsLogo->mTransformMatrix);

            mesh_translate(gMeshTotCoinsLogo, (START.x+35.0f)*9.0f*my_temp_mult, 30.0f, 5.0f*-9.0f*my_temp_mult);

            mesh_translate(gMeshTotCoinsLogo, 0.0f, 0.25f*sinf(3.0f*CRGame->time), 0.0f);
            mesh_rotate(gMeshTotCoinsLogo, sinf(0.5f*CRGame->time)*glm_rad(17.5f), &yAxis);
            mesh_scale(gMeshTotCoinsLogo, 0.5f, 0.5f, 0.5f);

            if (camMovingDown) {
                camAnim_t += (1.0f/90.0f);
                f_camAnim = easeInOutBack(camAnim_t);
                glm_vec3_lerp(camEyeMenu, camEyePlateauJeu, f_camAnim, camEyeLerpRes);
                glm_vec3_lerp(camViewDirMenu, camViewDirPlateauJeu, f_camAnim, camViewDirLerpRes);

                glm_vec3_copy(camEyeLerpRes, gApp->cam->cEye);
                glm_vec3_copy(camViewDirLerpRes, gApp->cam->cViewDirection);

                if (camAnim_t >= 1.0f) {
                    camMovingDown = 0;
                    CRGame->gameState = PLAY;

                    // Correction des potentiels décalages
                    glm_vec3_copy(camEyePlateauJeu, gApp->cam->cEye);
                    glm_vec3_copy(camViewDirPlateauJeu, gApp->cam->cViewDirection);
                }
            }
        } else if (gameState == PLAY) {
            // Pour arrêter la musique d'intro
            if (hasIntroMusicStarted) {
                hasIntroMusicStarted = 0;
                Mix_HaltChannel(CRGame->allSoundsInst[introMusicID]->channel);
            }

            // Récupération des coups
            move = ATTENDRE;

            if (isPlayerHuman) {
                move = playerInput();
            } else {
                // L'ia fera ses coups ici !
                if (iaWait <= 0) {
                    if (path_index >= path_length) {
                        if (path != NULL) {
                            free(path);
                        }
                        if (ia_coords != NULL) {
                            free(ia_coords);
                        }
                        path_index = 0;
                        time_beacon = get_time();
                        path = find_path_astar(CRGame->m, &path_length, 1);
                        // print_path_astar(path, path_length);

                        if (path == NULL || path_length == 0) {
                            move = ATTENDRE;
                            ia_coords = NULL;
                        } else {
                            ia_coords = directions_to_coords(CRGame->m, &CRGame->m->player, path, path_length);
                            updateCubes_iaViewObj(CRGame, path, path_length);
                        }
                    } else {
                        ia_dt = TICKS*(path_index+1.0f);
                        computer_dt = get_time()-time_beacon;

                        // On l'empêche d'agir avant. On ne peut contrôler le retard par contre
                        while (computer_dt < ia_dt) {
                            computer_dt = get_time()-time_beacon;
                        }

                        printf("Move %d | IA_dt: %f | Computer_dt: %f | Err: %f%%\n",
                                path_index, ia_dt, computer_dt, 100.0f*(computer_dt-ia_dt)/ia_dt);
                        
                        move = path[path_index];
                        path_index++;
                    }

                    iaWait = iaWaitInit;
                }
                // printf("IA Wait: %d\n", iaWait);
            }

            resMove = play(CRGame->m, move, &rollLink, &coinCollected);
            if (move != ATTENDRE) {
                startPlayerAnim(CRGame, ROTATION, move, resMove);
            }
            if (0 < path_index && path_index < path_length && iaWait == iaWaitInit) {
                printf("Move %d | Err. abs. pos: %f dist_unit\n",
                        path_index-1, dist_between(CRGame->m->player, ia_coords[path_index]));
            }
            
            // Mettre à jour l'affichage du chemin de l'IA après chaque mouvement
            if (!isPlayerHuman && path != NULL && path_length > 0) {
                // Créer un sous-tableau du chemin restant
                int remaining_length = path_length - path_index;
                if (remaining_length > 0) {
                    int *remaining_path = &path[path_index];
                    updateCubes_iaViewObj(CRGame, remaining_path, remaining_length);
                }
            }

            /* ATTENTION /!\
            play utilise le one_roll de la map. Si ça pose trop de problèmes pour la fluidité
            du gameplay il fera tout réunir ici !
            
            /!\ Ne pas oublier cette problématique
            */

            if (rollLink) {
                OneRollUpdate(CRGame);
                rollLink = 0;
            }

            if (coinCollected) {
                play_sound(CRGame->allSoundsInst[3]);
                coinCollected = 0;
            }

            // Conséquences d'un coup mortel - Game Over !
            if (resMove == -1) {
                // On réinitialise l'IA
                path_index = 0;
                path_length = 0;

                // Mise à jour du statut
                CRGame->gameState = GAMEOVER;

                // Son de décès...
                // Poule qui meurt
                play_sound(CRGame->allSoundsInst[23+(rand() % 2)]);

                // Animations
                int yPlayer = (int) CRGame->m->player.y;
                int riverDeathCond0 = ((move == OUEST || move == EST) && CRGame->m->surfaces[yPlayer] == RIVER);
                int riverDeathCond1 = (move == NORD && CRGame->m->surfaces[yPlayer+1] == RIVER);
                int riverDeathCond2 = (move == SUD && CRGame->m->surfaces[yPlayer-1] == RIVER);

                if (riverDeathCond0 || riverDeathCond1 || riverDeathCond2) {
                    startPlayerAnim(CRGame, PLOUF, move, resMove);
                } else {
                    startPlayerAnim(CRGame, MORT_AIGLE, move, resMove);
                }

                // Enregistrement de la partie dans la db
                ajouter_partie(db, CRGame->m->score, CRGame->m->argent);
            } else if (resMove == 2) {
                printf("ça va TROP vite?!\n");
            }
        } else if (gameState == GAMEOVER) {
            // Je sais pas encore quoi mettre là
        }

        /// Action des mobs & gestion des interactions ///
        bool *alarmStatus = move_objects(CRGame->m, CRGame->time);
        now = get_time();
        CRGame->dt = now - CRGame->time;
        iaWait -= 1;
        CRGame->time = now;
        Update3DObj(CRGame, my_temp_mult, alarmStatus);

        /// Animations du joueur ///
        playerAnimations(gameState, move, CRGame->dt);

        /// Animation caméra FirstPerson ///
        if (gameState != MENU) {
            if (camStyle == 1) {
                vec3 playerEye = {CRGame->playerModel->mTransformMatrix[3][0], CRGame->playerModel->mTransformMatrix[3][1]+1.0f, CRGame->playerModel->mTransformMatrix[3][2]};
                vec3 playerViewDir = {CRGame->playerModel->mTransformMatrix[2][0], CRGame->playerModel->mTransformMatrix[2][1], CRGame->playerModel->mTransformMatrix[2][2]};
                glm_vec3_normalize(playerViewDir);

                // On met tout ça dans notre caméra
                glm_vec3_copy(playerEye, gApp->cam->cEye);
                glm_vec3_copy(playerViewDir, gApp->cam->cViewDirection);
            } else if (camStyle == 2) {
                vec3 playerEye = {CRGame->playerModel->mTransformMatrix[3][0], CRGame->playerModel->mTransformMatrix[3][1]+3.0f, CRGame->playerModel->mTransformMatrix[3][2]+5.0f};
                vec3 playerViewDir = {0.0f, -glm_rad(25.0f), -1.0f};
                glm_vec3_normalize(playerViewDir);

                // On met tout ça dans notre caméra
                glm_vec3_copy(playerEye, gApp->cam->cEye);
                glm_vec3_copy(playerViewDir, gApp->cam->cViewDirection);
            } else {
                glm_vec3_copy(camEyePlateauJeu, gApp->cam->cEye);
                glm_vec3_copy(camViewDirPlateauJeu, gApp->cam->cViewDirection);
            }
        }

        /// Gestion des sons ///
        soundMaster(CRGame, move, resMove);

        /// Rendu graphique ///
        CR_Rendering(CRGame, gameState, camMovingDown);
    }

    // Zone de libération mémoire avant clôture
    CleanUp();

    if (path != NULL) {
        free(path);
    }
    if (ia_coords != NULL) {
        free(ia_coords);
    }

    return 0;
}
