#ifndef CAMERA_H
#define CAMERA_H

#include <cglm/cglm.h>

#define DEF_CAM_SPEED 10.0f
#define DEF_FOV glm_rad(45.0f)
#define DEF_NEAR_VISION_LIMIT 0.00f
#define DEF_FAR_VISION_LIMIT 25000.0f

typedef struct _camera {
    vec3 cEye;
    vec3 cViewDirection;
    vec3 cUpVector;

    vec2 oldMousePos;

    float camSpeed;
    float fov;
    float nearVisionLimit;
    float farVisionLimit;

    mat4 projectionMatrix;
} camera;

camera *create_camera(vec3 *eye, vec3 *viewDir, vec3 *upVect, float camSpeed, float fov, float nearVisLim, float farVisLim);
camera *create_default_cam(void);
void destroy_camera(camera *cam);

void getViewMatrix(camera* cam, mat4 *viewMatrixDest);
void setProjectionMatrix(camera *cam, float aspectRatio);
void getProjectionMatrix(camera *cam, mat4 *projMatrixDest);

void mouseLook(camera* cam, int mouseX, int mouseY);
void camMoveForward(camera* cam);
void camMoveBackward(camera* cam);
void camMoveLeft(camera* cam);
void camMoveRight(camera* cam);

#endif
