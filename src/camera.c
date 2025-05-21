#include "camera.h"
#include <stdlib.h>
#include <printf.h>

// Crée une nouvelle caméra
camera *create_camera(vec3 *eye, vec3 *viewDir, vec3 *upVect, float camSpeed, float fov, float nearVisLim, float farVisLim) {
    camera *new_cam = (camera*) malloc(sizeof(camera));
    
    glm_vec3_copy(*eye, new_cam->cEye);
    glm_vec3_copy(*viewDir, new_cam->cViewDirection);
    glm_vec3_copy(*upVect, new_cam->cUpVector);

    new_cam->camSpeed = camSpeed;
    new_cam->fov = fov;
    new_cam->nearVisionLimit = nearVisLim;
    new_cam->farVisionLimit = farVisLim;

    return new_cam;
}

// Crée une caméra définie par défaut
camera *create_default_cam(void) {
    vec3 eye = {0.0f, 0.0f, 0.0f};
    vec3 viewDir = {0.0f, 0.0f, -1.0f};
    vec3 upVect = {0.0f, 1.0f, 0.0f};
    
    return create_camera(&eye, &viewDir, &upVect, DEF_CAM_SPEED, DEF_FOV, DEF_NEAR_VISION_LIMIT, DEF_FAR_VISION_LIMIT); // Je peux utiliser & car je copie par la suite
}

// Libère la mémoire liée à une caméra
void destroy_camera(camera *cam) {
    free(cam);
}

// Renvoie la matrice de visualisation de la caméra cam dans viewMatrixDest 
void getViewMatrix(camera* cam, mat4 *viewMatrixDest) {
    vec3 eyePlusViewDir;
    glm_vec3_add(cam->cEye, cam->cViewDirection, eyePlusViewDir);
    glm_lookat(cam->cEye, eyePlusViewDir, cam->cUpVector, *viewMatrixDest);
}

void setProjectionMatrix(camera *cam, float aspectRatio) {
    /* /!\ On peut avoir de l'ortho ou de la perspective !!!!
    Se renseigner plus, si ça se trouve on peut passer de l'un à l'autre
    d'un coup de matrice. /!\ */
    // Pour ce premier essai, je tente la perspective avec le tuto

    // glm_ortho(1280.f/2.f, -1280.f/2.f, -720.f/2, 720.f/2, cam->nearVisionLimit, cam->farVisionLimit, cam->projectionMatrix);
    glm_perspective(cam->fov, aspectRatio,
        cam->nearVisionLimit, cam->farVisionLimit,
        cam->projectionMatrix);
}

void getProjectionMatrix(camera *cam, mat4 *projMatrixDest) {
    glm_mat4_copy(cam->projectionMatrix, *projMatrixDest);
}

void mouseLook(camera* cam, int mouseX, int mouseY) {
    vec2 currentCamPos = {mouseX, mouseY};
    
    static int firstLook = 1;
    if (firstLook) {
        glm_vec2_copy(currentCamPos, cam->oldMousePos);
        firstLook = 0;
    }
    
    vec2 mouseDelta;
    glm_vec2_sub(cam->oldMousePos, currentCamPos, mouseDelta);

    vec3 rightVector;
    glm_vec3_rotate(cam->cViewDirection, glm_rad(mouseDelta[0]/2.0f), cam->cUpVector);

    glm_vec3_crossn(cam->cViewDirection, cam->cUpVector, rightVector);
    glm_vec3_rotate(cam->cViewDirection, glm_rad(mouseDelta[1]/2.0f), rightVector);
    
    glm_normalize(cam->cViewDirection); // Normaliser le vecteur de direction.

    // Sauvegarde car maintenant l'actuelle est l'ancienne position
    glm_vec2_copy(currentCamPos, cam->oldMousePos);
}

void camMoveForward(camera* cam) {
    vec3 offset;
    glm_vec3_scale(cam->cViewDirection, cam->camSpeed, offset);
    glm_vec3_add(cam->cEye, offset, cam->cEye);
}

void camMoveBackward(camera* cam) {
    vec3 offset;
    glm_vec3_scale(cam->cViewDirection, -(cam->camSpeed), offset);
    glm_vec3_add(cam->cEye, offset, cam->cEye);
}

void camMoveLeft(camera* cam) {
    vec3 rightVector;
    glm_vec3_crossn(cam->cViewDirection, cam->cUpVector, rightVector);
    glm_vec3_scale(rightVector, -(cam->camSpeed), rightVector);
    glm_vec3_add(cam->cEye, rightVector, cam->cEye);
}

void camMoveRight(camera* cam) {
    vec3 rightVector;
    glm_vec3_crossn(cam->cViewDirection, cam->cUpVector, rightVector);
    glm_vec3_scale(rightVector, cam->camSpeed, rightVector);
    glm_vec3_add(cam->cEye, rightVector, cam->cEye);
}
