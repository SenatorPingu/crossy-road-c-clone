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

    glm_mat4_identity(new_mesh->mTransformMatrix);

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
    printf("Angle : %f\n", rotAngle);
    glm_rotate(mesh->mTransformMatrix, rotAngle, *axis);
}

void mesh_scale(Mesh3D *mesh, float x, float y, float z) {
    // Changement d'échelle du mesh (Scale) - Etirons, compressons...
    vec3 vect_scale = {x, y, z};
    glm_scale(mesh->mTransformMatrix, vect_scale);
}