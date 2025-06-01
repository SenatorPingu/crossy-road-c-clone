#ifndef APP_ELEM_H
#define APP_ELEM_H

#include <SDL2/SDL.h>
#include "gl.h"

#include "camera.h"
#include "map.h"
#include "conventions.h"
#include "data_base.h"
#include "shader.h"
#include "audio.h"

typedef struct _App {
    // Taille de la fenêtre d'app
    int scrWidth, scrHeight;
    float aspectRatio;

    // Objets fenêtre et Context OpenGL
    SDL_Window *window;
    SDL_GLContext openGLContext;

    // Statut application
    int running;

    // Shader
    Shader *mainShader;
    Shader *textShader;

    // Caméra
    camera *cam;
} App;

App *create_Application(int width, int height);
void destroy_Application(App *app);

typedef struct _Mesh3D {
    // Vertex Array Object (VAO)
    GLuint vertexArrayObject;
    // Vertex Buffer Object (VBO)
    GLuint vertexBufferObject;
    // Element Buffer Object (EBO)
    GLuint elementBufferObject;

    // Information sur le mesh (Vertex, couleur, ...)
    int id;
    int vertexCount;
    int faceCount;
    GLfloat *vertexProperties;
    GLuint *elementBufferData;

    // Matrice du modèle -- Transformation de l'objet
    mat4 mTransformMatrix;

    // Shader
    GLuint meshPipeline;
} Mesh3D;

Mesh3D *create_mesh(void);
void destroy_mesh(Mesh3D *mesh);

void set_mesh_pipeline(Mesh3D *mesh, GLuint mPipeline);
void mesh_specification_deletion(Mesh3D *mesh);

void mesh_translate(Mesh3D *mesh, float x, float y, float z);
void mesh_rotate(Mesh3D *mesh, float rotAngle, vec3 *axis);
void mesh_scale(Mesh3D *mesh, float x, float y, float z);
void mesh_setPos(Mesh3D *mesh, float x, float y, float z);

typedef struct _ObjectData {
    int id;

    int vertexCount,faceCount;
    GLfloat *vertexProperties;
    GLuint *elementBufferData;
} ObjectData;

ObjectData *create_objectData(int object_id);
void destroy_objectData(ObjectData *objData);

ObjectData *loadObjectDataFromFile(int object_id, char *filename);
void loadObjDataIntoMesh(ObjectData** allObjData, int obj_id, Mesh3D *mesh);

// Statuts de jeu
#define MENU 0
#define PLAY 1
#define GAMEOVER 2

// Animation ID
#define ROTATION 0
#define JUMP_AHEAD 1
#define MORT_AIGLE 2
#define PLOUF 3

typedef struct _CrossyRoadGame {
    /* STRUCTURE A COMPLETER AVEC D'AUTRES ELEMENTS SI NECESSAIRE
    /!\ Attention à bien initialiser tout ce beau monde /!\ */

    // Statut du jeu
    int gameState;

    // Stockage de données
    Mesh3D *playerModel;
    Mesh3D *eagleModel;

    ObjectData **allObjectsData;
    int objectDataCount;

    ObjectData **allCharacterData;
    int objCaracterCount;

    ObjectData **allExtraData;
    int objExtraCount;

    SoundInstance **allSoundsInst;
    int soundsCount;

    int iaViewMaxSeg;
    Mesh3D **iaViewObj;

    map *m;
    Mesh3D ***map3DTiles;
    Mesh3D ***currentObjects;
    Mesh3D ***powerupsObj;

    // Variables temporelles
    float time;
    float dt;

    // Propriétés Joueur
    int lastFacedDir;
    int savedAnimFacedDir;

    // Propriétés Animations
    int animID;
    float t_anim;
    int savedResMove;
    float deathOffset;
} CrossyRoadGame;

CrossyRoadGame* create_CrossyRoadGame(sqlite3 *db);
void destroy_CrossyRoadGame(CrossyRoadGame *CRGame);

void loadRessourcesForGame(sqlite3 *db, CrossyRoadGame *CRGame);

void init_iaViewObj(CrossyRoadGame *CRGame, int maxSeg);
void free_iaViewObj(CrossyRoadGame *CRGame);

#endif
