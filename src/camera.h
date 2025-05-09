#include <cglm/cglm.h>

#ifndef CAMERA_H
#define CAMERA_H

typedef struct _camera {
    vec3 cEye;
    vec3 cViewDirection;
    vec3 cUpVector;

    vec2 oldMousePos;
} camera;

camera *create_camera(vec3 *eye, vec3 *viewDir, vec3 *upVect);
camera *create_default_cam(void);
void destroy_camera(camera *cam);

void getViewMatrix(camera* cam, mat4 *viewMatrixDest);

void mouseLook(camera* cam, int mouseX, int mouseY);
void camMoveForward(camera* cam, float speed);
void camMoveBackward(camera* cam, float speed);
void camMoveLeft(camera* cam, float speed);
void camMoveRight(camera* cam, float speed);

#endif
