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
    int isFillingFloor = 1;
    Stack *floorStack = createStack();
    Stack *fracPartStack = createStack();
    // Fin de la mise en place. //

    // Line 3 - Nombre de vertex
    for (int i = 0; i < 3; i++) { // Déplacement jusqu'à la bonne ligne
        line = fgets(buffer, length, f);
        i_line++;
    }
    while ((ch = fgetc(f)) != '\n') { // Parsing via la stack
        if (isdigit(ch)) {
            empile((ch-48), floorStack);
        }
    }
    new_mesh->vertexCount = (int) fromFloorStackToF0(floorStack);
    printf("Vertex count : %d\n", new_mesh->vertexCount);

    freeStack(floorStack);
    floorStack = createStack();

    // Line 10 - Nombre de faces
    for (int i = 0; i < 6; i++) { // Déplacement jusqu'à la bonne ligne
        line = fgets(buffer, length, f);
        i_line++;
    }
    while ((ch = fgetc(f)) != '\n') { // Parsing via la stack
        if (isdigit(ch)) {
            empile((ch-48), floorStack);
        }
    }
    new_mesh->faceCount = (int) fromFloorStackToF0(floorStack);
    printf("Face count : %d\n", new_mesh->faceCount);

    freeStack(floorStack);
    floorStack = createStack();

    // Déplacement jusqu'à la bonne ligne pour la suite... 
    for (int i = 0; i < 2; i++) { 
        line = fgets(buffer, length, f);
        i_line++;
    }

    // Récupération des données sur les verteces
    GLfloat *vertexProperties = (GLfloat*) malloc(6 * new_mesh->vertexCount * sizeof(GLfloat));
    int k = 0;
    float mult = 1.0f;
    while (k < 6 * new_mesh->vertexCount) {
        ch = fgetc(f);
        if (isdigit(ch)) {
            if (isFillingFloor) {
                empile((ch-48), floorStack);
            } else {
                empile((ch-48), fracPartStack);
            }
        } else if (ch == 32 || ch == 10) {
            // Il y a un espace ou un retour à la ligne donc un nombre a été lu. Il faut l'ajouter.
            vertexProperties[k] = (GLfloat) mult * (fromFloorStackToF0(floorStack) + fromFracPartStackToF1(fracPartStack));
            k++;

            // Réinitialisation
            freeStack(floorStack);
            freeStack(fracPartStack);
            floorStack = createStack();
            fracPartStack = createStack();
            isFillingFloor = 1;
            mult = 1.0f;
        } else if (ch == 46) {
            // Lecture d'un point ! On change de stack
            isFillingFloor = 0;
        } else if (ch == 45) {
            // Nombre négatif!
            mult = -1.0f;
        }
    }
    new_mesh->vertexProperties = vertexProperties;

    // Récupération des données sur les faces
    GLuint *elementBufferData = (GLuint*) malloc(2 * 3 * new_mesh->faceCount * sizeof(GLuint));
    k = 0;
    int k_EBD = 0;
    ch = fgetc(f); ch = fgetc(f);
    GLuint v0 = 0U; GLuint v1 = 0U; GLuint v2 = 0U; GLuint v3 = 0U;
    while (k < 4*new_mesh->faceCount) {
        ch = fgetc(f);
        if (isdigit(ch)) {
            empile((ch-48), floorStack);
        } else if (ch == 32 || ch == 10) {
            // On va d'abord stocker les valeurs puis les placer dans  l'ElementBufferData
            switch (k%4) {
            case 0:
                v0 = (GLuint) (fromFloorStackToF0(floorStack));
                break;
            case 1:
                v1 = (GLuint) (fromFloorStackToF0(floorStack));
                break;
            case 2:
                v2 = (GLuint) (fromFloorStackToF0(floorStack));
                break;
            case 3:
                v3 = (GLuint) (fromFloorStackToF0(floorStack));
                
                // On a toutes les valeurs ! On peut les stocker
                elementBufferData[k_EBD+0] = v3;
                elementBufferData[k_EBD+1] = v1;
                elementBufferData[k_EBD+2] = v0;

                elementBufferData[k_EBD+3] = v3;
                elementBufferData[k_EBD+4] = v2;
                elementBufferData[k_EBD+5] = v1;

                k_EBD = k_EBD + 6;
                break;
            default:
                break;
            }

            // Il y a un espace ou un retour à la ligne donc un nombre a été lu. Il faut l'ajouter.
            k++;

            // Réinitialisation
            freeStack(floorStack);
            floorStack = createStack();

            // Décalage lié à la fin de ligne -> Eliminer le "4 "
            if (ch == 10) {
                ch = fgetc(f); ch = fgetc(f);
            }
        }
    }
    new_mesh->elementBufferData = elementBufferData;

    for (int iHelp = 0; iHelp < 6*(new_mesh->faceCount-1); iHelp++) {
        printf("Triangle 1 : %d, %d, %d - Triangle 2 : %d, %d, %d - Compte : %d\n", 
                elementBufferData[iHelp], elementBufferData[iHelp+1], elementBufferData[iHelp+2],
                elementBufferData[iHelp+3], elementBufferData[iHelp+4], elementBufferData[iHelp+5], iHelp);
    }

    // Fermeture du fichier et vérification
    if (fclose(f)) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error when closing a file after loading a mesh : %s", SDL_GetError());
    }
    free(buffer);
    freeStack(floorStack);
    freeStack(fracPartStack);

    // Retour
    return new_mesh;
}