#include "app_elem.h"
#include <stdlib.h>
#include "stack.h"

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

    if (mesh->vertexProperties != NULL) {
        free(mesh->vertexProperties);
    }
    if (mesh->elementBufferData != NULL) {
        free(mesh->elementBufferData);
    }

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

Mesh3D *loadMeshFromFile(char *filename) {
    // Nouveau mesh
    Mesh3D *new_mesh = create_mesh();

    // Ouverture du fichier et vérification
    FILE *f = fopen(filename, "r");
    if (!f) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error when opening a file to load a mesh : %s", SDL_GetError());
    }

    // Détermination longueur fichier
    fseek(f, 0, SEEK_END); // 0 octet à partir de la fin
    int length = ftell(f);
    fseek(f, 0, SEEK_SET); // Retour au début

    ///// Lecture du fichier /////
    char *buffer = (char*) malloc((length+1) * sizeof(char));
    char *line;
    int i_line = -1;

    // Mise en place. //
    char ch;
    // Fin de la mise en place. //

    // Line 3 - Nombre de vertex
    for (int i = 0; i < 4; i++) {
        line = fgets(buffer, length, f);
        i_line++;
    }
    while ((ch = fgetc(f)) != '\n') {
        if (isdigit(ch)) {
            // Ajout à la pile
        }
    }
    printf("Line %d - %s\n", i_line, buffer);
    new_mesh->vertexCount = 0;

    // Line 10 - Nombre de faces
    for (int i = 0; i < 7; i++) {
        line = fgets(buffer, length, f);
        i_line++;
    }
    printf("Line %d - %s\n", i_line, buffer);
    new_mesh->faceCount = 0;

    // 
    while ((line = fgets(buffer, length, f))) {
        i_line++;
        printf("Line %d - %s\n", i_line, buffer);

        if (i_line>15) {
            break;
        }
    }

    // Récupération des données sur les verteces
    GLfloat vertexProperties[6 * new_mesh->vertexCount]; // A changer pour en faire des éléments malloc-és
    //GLfloat *vertexProperties = (GLfloat*) malloc(6 * new_mesh->vertexCount * sizeof(GLfloat));
    for (int i = 0; i < new_mesh->vertexCount; i++) {

    }

    // Récupération des données sur les faces
    GLuint elementBufferData[2 * new_mesh->faceCount]; // A changer pour en faire des éléments malloc-és
    for (int i = 0; i < new_mesh->faceCount; i++) {
        
    }

    // Fermeture du fichier et vérification
    if (fclose(f)) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error when closing a file after loading a mesh : %s", SDL_GetError());
    }
    free(buffer);

    // Retour
    return new_mesh;
}