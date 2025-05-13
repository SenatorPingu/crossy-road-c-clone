#ifndef APP_ELEM_H
#define APP_ELEM_H

#include <SDL2/SDL.h>
#include "gl.h"

#include "camera.h"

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
    GLuint graphicsPipelineShaderProgram;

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
    int vertexCount;
    int faceCount;
    const GLfloat *vertexProperties;
    const GLuint *elementBufferData;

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

Mesh3D *loadMeshFromFile(char *filename);

#endif
