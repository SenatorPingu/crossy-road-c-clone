#include "camera.h"
#include <stdlib.h>

camera *create_camera(vec3 *eye, vec3 *viewDir, vec3 *upVect) {
    camera *new_cam = (camera*) malloc(sizeof(camera));
    glm_vec3_copy(*eye, new_cam->cEye);
    glm_vec3_copy(*viewDir, new_cam->cViewDirection);
    glm_vec3_copy(*upVect, new_cam->cUpVector);
    return new_cam;
}

camera *create_default_cam(void) {
    vec3 eye = {0.0f, 0.0f, 0.0f};
    vec3 viewDir = {0.0f, 0.0f, -1.0f};
    vec3 upVect = {0.0f, 1.0f, 1.0f};
    return create_camera(&eye, &viewDir, &upVect); // Je peux utiliser & car je copie par la suite
}

void destroy_camera(camera *cam) {
    free(cam);
}

void getViewMatrix(camera* cam, mat4 *viewMatrixDest) {
    glm_lookat(cam->cEye, cam->cViewDirection, cam->cUpVector, *viewMatrixDest);
}

void camMoveForward(camera* cam, float speed) {
    vec3 offset = {0.0f, 0.0f, -speed};
    glm_vec3_add(cam->cEye, offset, cam->cEye);
}

void camMoveBackward(camera* cam, float speed) {
    vec3 offset = {0.0f, 0.0f, speed};
    glm_vec3_add(cam->cEye, offset, cam->cEye);
}
void camMoveLeft(camera* cam, float speed);
void camMoveRight(camera* cam, float speed);

