#include "app_elem.h"
#include <stdlib.h>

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

    return new_mesh;
}

void destroy_mesh(Mesh3D *mesh) {
    // Pour le moment, rien de supplémentaire est malloc-é donc seul la libération du mesh est nécessaire
    free(mesh);
}

void set_mesh_pipeline(Mesh3D *mesh, GLuint mPipeline) {
    mesh->meshPipeline = mPipeline;
}

void mesh_specification_deletion(Mesh3D *mesh) {
    glDeleteBuffers(1, &mesh->vertexBufferObject);
    glDeleteVertexArrays(1, &mesh->vertexArrayObject);
}
