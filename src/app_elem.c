#include "app_elem.h"
#include <stdlib.h>
#include <string.h>

App *create_Application(int width, int height) {
    App *new_app = (App*) malloc(sizeof(App));

    new_app->scrWidth = width;
    new_app->scrHeight = height;
    // L'aspectRatio est calculé et non fourni
    new_app->aspectRatio = ((float) width)/((float) height);

    // Association fenêtre et context
    new_app->window = NULL;
    //new_app->openGLContext = NULL;

    // Démarrage
    new_app->running = 1;

    // Shader
    new_app->graphicsPipelineShaderProgram = (GLuint) 0;

    // Caméra
    new_app->cam = NULL;

    return new_app;
}

void destroy_Application(App *app) {
    // Free caméra (seulement celle associée à l'app à ce moment)
    destroy_camera(app->cam);

    // Destruction du context et de la fenêtre
    SDL_GL_DeleteContext(app->openGLContext);
    SDL_DestroyWindow(app->window);

    // Suppression de la graphics pipeline
    glDeleteProgram(app->graphicsPipelineShaderProgram);

    // Free application - Fin.
    free(app);
}

Mesh3D *create_mesh(void) {
    Mesh3D *new_mesh = (Mesh3D*) malloc(sizeof(Mesh3D));

    new_mesh->vertexArrayObject = (GLuint) 0;
    new_mesh->vertexBufferObject = (GLuint) 0;
    new_mesh->elementBufferObject = (GLuint) 0;

    new_mesh->meshPipeline = (GLuint) 0;

    glm_mat4_identity(new_mesh->mTransformMatrix);

    new_mesh->vertexCount = 0;
    new_mesh->faceCount = 0;
    new_mesh->vertexProperties = NULL;
    new_mesh->elementBufferData = NULL;

    return new_mesh;
}

void mesh_specification_deletion(Mesh3D *mesh) {
    glDeleteBuffers(1, &mesh->vertexBufferObject);
    glDeleteVertexArrays(1, &mesh->vertexArrayObject);
}

void destroy_mesh(Mesh3D *mesh) {
    mesh_specification_deletion(mesh);

    free(mesh);
}

void set_mesh_pipeline(Mesh3D *mesh, GLuint mPipeline) {
    mesh->meshPipeline = mPipeline;
}

void mesh_translate(Mesh3D *mesh, float x, float y, float z) {
    // Translation du mesh
    vec3 vect_translate = {x, y, z};
    glm_translate(mesh->mTransformMatrix, vect_translate);
}

void mesh_rotate(Mesh3D *mesh, float rotAngle, vec3 *axis) {
    // Rotation du mesh - Tournons, tournons...
    glm_rotate(mesh->mTransformMatrix, rotAngle, *axis);
}

void mesh_scale(Mesh3D *mesh, float x, float y, float z) {
    // Changement d'échelle du mesh (Scale) - Etirons, compressons...
    vec3 vect_scale = {x, y, z};
    glm_scale(mesh->mTransformMatrix, vect_scale);
}

// Mesh3D *loadMeshFromFile(char *filename) {
//     // Nouveau mesh
//     Mesh3D *new_mesh = create_mesh();

//     // Ouverture du fichier et vérification
//     FILE *f = fopen(filename, "r");
//     if (!f) {
//         SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error when opening a file to load a mesh : %s", SDL_GetError());
//     }

//     // Détermination longueur fichier
//     fseek(f, 0, SEEK_END); // 0 octet à partir de la fin
//     int length = ftell(f);
//     fseek(f, 0, SEEK_SET); // Retour au début

//     ///// Lecture du fichier /////
//     char *buffer = (char*) malloc((length+1) * sizeof(char));
//     char *line;
//     int i_line = -1;
//     int count = 0;

//     // Line 3 - Nombre de vertex
//     for (int i = 0; i < 4; i++) { // Déplacement jusqu'à la bonne ligne
//         line = fgets(buffer, length, f);
//         i_line++;
//     }
//     sscanf(line, "element vertex %d", &count);
//     new_mesh->vertexCount = count;
//     printf("Vertex count : %d\n", new_mesh->vertexCount);

//     // Line 10 - Nombre de faces
//     for (int i = 0; i < 7; i++) { // Déplacement jusqu'à la bonne ligne
//         line = fgets(buffer, length, f);
//         i_line++;
//     }
//     sscanf(line, "element face %d", &count);
//     new_mesh->faceCount = count;
//     printf("Face count : %d\n", new_mesh->faceCount);

//     // Déplacement jusqu'à la bonne ligne pour la suite... 
//     for (int i = 0; i < 2; i++) { 
//         line = fgets(buffer, length, f);
//         i_line++;
//     }

//     // Récupération des données sur les verteces
//     GLfloat *vertexProperties = (GLfloat*) malloc(6 * new_mesh->vertexCount * sizeof(GLfloat));
//     float x,y,z, r,g,b;
//     for (int i = 0; i < new_mesh->vertexCount; i++) { 
//         line = fgets(buffer, length, f);
//         sscanf(line, "%f %f %f %f %f %f", &x, &y, &z, &r, &g, &b);
//         vertexProperties[6*i+0] = (GLfloat) x;
//         vertexProperties[6*i+1] = (GLfloat) y;
//         vertexProperties[6*i+2] = (GLfloat) z;
//         vertexProperties[6*i+3] = (GLfloat) r;
//         vertexProperties[6*i+4] = (GLfloat) g;
//         vertexProperties[6*i+5] = (GLfloat) b;
//     }
//     new_mesh->vertexProperties = vertexProperties;

//     // Récupération des données sur les faces
//     GLuint *elementBufferData = (GLuint*) malloc(2 * 3 * new_mesh->faceCount * sizeof(GLuint));
//     int v0,v1,v2,v3;
//     for (int i = 0; i < new_mesh->faceCount; i++) {
//         line = fgets(buffer, length, f);
//         sscanf(line, "4 %d %d %d %d", &v0, &v1, &v2, &v3);
//         elementBufferData[6*i+0] = (GLuint) v3;
//         elementBufferData[6*i+1] = (GLuint) v1;
//         elementBufferData[6*i+2] = (GLuint) v0;

//         elementBufferData[6*i+3] = (GLuint) v3;
//         elementBufferData[6*i+4] = (GLuint) v2;
//         elementBufferData[6*i+5] = (GLuint) v1;
//     }
//     new_mesh->elementBufferData = elementBufferData;

//     for (int iHelp = 0; iHelp < (new_mesh->faceCount); iHelp++) {
//         printf("Triangle 1 : %d, %d, %d - Triangle 2 : %d, %d, %d - Compte : %d\n", 
//                 elementBufferData[6*iHelp], elementBufferData[6*iHelp+1], elementBufferData[6*iHelp+2],
//                 elementBufferData[6*iHelp+3], elementBufferData[6*iHelp+4], elementBufferData[6*iHelp+5], iHelp);
//     }

//     // Fermeture du fichier et vérification
//     if (fclose(f)) {
//         SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error when closing a file after loading a mesh : %s", SDL_GetError());
//     }
//     free(buffer);

//     // Retour
//     return new_mesh;
// }

ObjectData *create_objectData(int object_id) {
    ObjectData *new_objData = (ObjectData*) malloc(sizeof(ObjectData));
    
    new_objData->id = object_id;
    new_objData->vertexCount = 0;
    new_objData->faceCount = 0;
    new_objData->vertexProperties = NULL;
    new_objData->elementBufferData = NULL;

    return new_objData;
}

void destroy_objectData(ObjectData *objData) {
    // Libération des données chargées
    if (objData->vertexProperties != NULL) {
        free(objData->vertexProperties);
    }
    if (objData->elementBufferData != NULL) {
        free(objData->elementBufferData);
    }

    // Libération de la structure
    free(objData);
}

ObjectData *loadObjectDataFromFile(int object_id, char *filename) {
    // Nouveau objectData pour un mesh
    ObjectData *new_objectData = create_objectData(object_id);

    // Ouverture du fichier et vérification
    FILE *f = fopen(filename, "r");
    if (!f) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error when opening a file to load an object data : %s", SDL_GetError());
    }

    // Détermination longueur fichier
    fseek(f, 0, SEEK_END); // 0 octet à partir de la fin
    int length = ftell(f);
    fseek(f, 0, SEEK_SET); // Retour au début

    ///// Lecture du fichier /////
    char *buffer = (char*) malloc((length+1) * sizeof(char));
    char *line;
    int count = 0;

    // Line 3 - Nombre de vertex
    for (int i = 0; i < 4; i++) { // Déplacement jusqu'à la bonne ligne
        line = fgets(buffer, length, f);
    }
    sscanf(line, "element vertex %d", &count);
    new_objectData->vertexCount = count;
    // printf("Vertex count : %d\n", new_objectData->vertexCount);

    // Line 10 - Nombre de faces
    for (int i = 0; i < 7; i++) { // Déplacement jusqu'à la bonne ligne
        line = fgets(buffer, length, f);
    }
    sscanf(line, "element face %d", &count);
    new_objectData->faceCount = count;
    // printf("Face count : %d\n", new_objectData->faceCount);

    // Déplacement jusqu'à la bonne ligne pour la suite... 
    for (int i = 0; i < 2; i++) { 
        line = fgets(buffer, length, f);
    }

    // Récupération des données sur les verteces
    GLfloat *vertexProperties = (GLfloat*) malloc(6 * new_objectData->vertexCount * sizeof(GLfloat));
    float x,y,z, r,g,b;
    for (int i = 0; i < new_objectData->vertexCount; i++) { 
        line = fgets(buffer, length, f);
        sscanf(line, "%f %f %f %f %f %f", &x, &y, &z, &r, &g, &b);
        vertexProperties[6*i+0] = (GLfloat) x;
        vertexProperties[6*i+1] = (GLfloat) y;
        vertexProperties[6*i+2] = (GLfloat) z;
        vertexProperties[6*i+3] = (GLfloat) r;
        vertexProperties[6*i+4] = (GLfloat) g;
        vertexProperties[6*i+5] = (GLfloat) b;
    }
    new_objectData->vertexProperties = vertexProperties;

    // Récupération des données sur les faces
    GLuint *elementBufferData = (GLuint*) malloc(2 * 3 * new_objectData->faceCount * sizeof(GLuint));
    int v0,v1,v2,v3;
    for (int i = 0; i < new_objectData->faceCount; i++) {
        line = fgets(buffer, length, f);
        sscanf(line, "4 %d %d %d %d", &v0, &v1, &v2, &v3);
        elementBufferData[6*i+0] = (GLuint) v0;
        elementBufferData[6*i+1] = (GLuint) v1;
        elementBufferData[6*i+2] = (GLuint) v2;

        elementBufferData[6*i+3] = (GLuint) v0;
        elementBufferData[6*i+4] = (GLuint) v2;
        elementBufferData[6*i+5] = (GLuint) v3;
    }
    new_objectData->elementBufferData = elementBufferData;

    // Fermeture du fichier et vérification
    if (fclose(f)) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error when closing a file after loading a mesh : %s", SDL_GetError());
    }
    free(buffer);

    // Retour
    return new_objectData;
}

void loadObjDataIntoMesh(ObjectData** allObjData, int obj_id, Mesh3D *mesh) {
    ObjectData *selectedObjData = allObjData[obj_id];
    mesh->vertexCount = selectedObjData->vertexCount;
    mesh->vertexProperties = selectedObjData->vertexProperties;
    mesh->faceCount = selectedObjData->faceCount;
    mesh->elementBufferData = selectedObjData->elementBufferData;
}

CrossyRoadGame* create_CrossyRoadGame(sqlite3 *db) {
    CrossyRoadGame *new_CRGame = (CrossyRoadGame*) malloc(sizeof(CrossyRoadGame));

    new_CRGame->allObjectsData = NULL;
    new_CRGame->objectDataCount = 0;

    new_CRGame->allCharacterData = NULL;
    new_CRGame->objCaracterCount = 0;

    new_CRGame->currentObjects = NULL;
    new_CRGame->map3DTiles = NULL;

    // Chargement des données
    loadRessourcesForGame(db, new_CRGame);

    // Création du personnage
    new_CRGame->playerModel = create_mesh();
    loadObjDataIntoMesh(new_CRGame->allCharacterData, 0, new_CRGame->playerModel);
    //mesh_scale(new_CRGame->playerModel, 0.1f, 0.1f, 0.1f);
    //mesh_rotate(new_CRGame->playerModel, glm_rad(180.0f), &yAxis);

    // Génération de la map
    new_CRGame->m = init_map();
    Mesh3D ***map3DTiles = (Mesh3D***) malloc(LENGTH * sizeof(Mesh3D**));
    for (int y = 0; y < LENGTH; y++) {
        map3DTiles[y] = (Mesh3D**) malloc(WIDTH * sizeof(Mesh3D*));
        for (int x = 0; x < WIDTH; x++) {
            map3DTiles[y][x] = create_mesh();
        }
    }
    new_CRGame->map3DTiles = map3DTiles;

    // Génération de la liste des objets de la map
    Mesh3D ***currentObj = (Mesh3D***) malloc(LENGTH * sizeof(Mesh3D**));
    for (int y = 0; y < LENGTH; y++) {
        currentObj[y] = (Mesh3D**) malloc(WIDTH * sizeof(Mesh3D*));
        for (int x = 0; x < WIDTH; x++) {
            currentObj[y][x] = create_mesh();
        }
    }
    new_CRGame->currentObjects = currentObj;

    return new_CRGame;
}

void destroy_CrossyRoadGame(CrossyRoadGame *CRGame) {
    // A régler très rapidement
    
    // Libération Pré-chargement Personnages
    for (int i_ch = 0; i_ch < CRGame->objCaracterCount; i_ch++) {
        destroy_objectData(CRGame->allCharacterData[i_ch]);
    }
    free(CRGame->allCharacterData);   
    
    // Libération Personnage
    destroy_mesh(CRGame->playerModel);

    // Libération Pré-chargement Objets
    for (int i_obj = 0; i_obj < CRGame->objectDataCount; i_obj++) {
        destroy_objectData(CRGame->allObjectsData[i_obj]);
    }
    free(CRGame->allObjectsData); 

    // Libération map
    for (int y = 0; y < LENGTH; y++) {
        for (int x = 0; x < WIDTH; x++) {
            destroy_mesh(CRGame->map3DTiles[y][x]);
        }
        free(CRGame->map3DTiles[y]);
    }
    free(CRGame->map3DTiles); // Matrice des meshs pour la map
    free_map(CRGame->m); // Matrice de la map

    // Libération de la liste des objets (Mesh3D) sur la map
    for (int y = 0; y < LENGTH; y++) {
        for (int x = 0; x < WIDTH; x++) {
            destroy_mesh(CRGame->currentObjects[y][x]);
        }
        free(CRGame->currentObjects[y]);
    }
    free(CRGame->currentObjects); // Matrice des meshs pour la map

    // Libération de la structure
    free(CRGame);
}

void loadRessourcesForGame(sqlite3 *db, CrossyRoadGame *CRGame) {
    // A régler très rapidement
    int TotNbCharacters = count_skins(db); // Faire une fonction avec la db
    int TotNbObj = count_objets(db); // Faire une fonction avec la db
    
    printf("skins : %d - obj : %d\n", TotNbCharacters, TotNbObj);

    // Personnages
    CRGame->objCaracterCount = TotNbCharacters;
    CRGame->allCharacterData = (ObjectData**) malloc(TotNbCharacters * sizeof(ObjectData*));
    for (int i_ch = 0; i_ch < TotNbCharacters; i_ch++) {
        CRGame->allCharacterData[i_ch] = loadObjectDataFromFile(i_ch, "3D_Assets/Characters/Chicken.ply");
    }

    // Objets
    CRGame->allObjectsData = (ObjectData**) malloc(TotNbObj * sizeof(ObjectData*));
    CRGame->objectDataCount = TotNbObj;
    for (int i_obj = 0; i_obj < TotNbObj; i_obj++) {
        char *filename = get_fichier_objet(db, 0, i_obj);
        CRGame->allObjectsData[i_obj] = loadObjectDataFromFile(i_obj, filename);
        free(filename);
    }
}
