#ifndef APP_ELEM_H
#define APP_ELEM_H

#include <SDL2/SDL.h>
#include "gl.h"

#include "camera.h"
#include "map.h"
#include "conventions.h"
#include "data_base.h"
#include "shader.h"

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

typedef struct _CrossyRoadGame {
    /* STRUCTURE A COMPLETER AVEC D'AUTRES ELEMENTS SI NECESSAIRE
    /!\ Attention à bien initialiser tout ce beau monde /!\ */

    ObjectData **allObjectsData;
    int objectDataCount;

    Mesh3D *playerModel;

    ObjectData **allCharacterData;
    int objCaracterCount;

    ObjectData **allExtraData;
    int objExtraCount;

    map *m;
    Mesh3D ***map3DTiles;
    Mesh3D ***currentObjects;
    Mesh3D ***powerupsObj;

    int iaViewMaxSeg;
    Mesh3D **iaViewObj;

    // Propriétés Joueur
    int lastFacedDir;
    // int game_over;
} CrossyRoadGame;

CrossyRoadGame* create_CrossyRoadGame(sqlite3 *db);
void destroy_CrossyRoadGame(CrossyRoadGame *CRGame);

void loadRessourcesForGame(sqlite3 *db, CrossyRoadGame *CRGame);

#define MESH_ID_IA_SEGMENT 9999
void init_iaViewObj(App *gApp, CrossyRoadGame *CRGame, int maxSeg);
void update_iaViewObj(CrossyRoadGame *CRGame, int *path, int pathLength);
void free_iaViewObj(CrossyRoadGame *CRGame);

#endif
