#ifndef SHADER_H
#define SHADER_H

#include <stdio.h>
#include <SDL.h>
#include "gl.h"

typedef struct _Shader {
    // The program ID
    unsigned int ID;

} Shader;

/*!
    @brief Cette fonction charge les programmes utilisés par les shaders via un fichier texte donné en argument

    @param filename Nom du fichier contenant le code source du shader
    @return Le code source des shaders sous le type const char*
*/
const char *LoadShaderAsString(char *filename);

/*!
    @brief Cette fonction charge les programmes utilisés par les shaders via un fichier texte donné en argument

    @param filename Nom du fichier contenant le code source du shader
    @return Le code source des shaders sous le type const char*
*/
GLuint CompileShader(GLuint type, const char* source);
GLuint CreateShaderProgram(const char* vertexshaderSource, const char* fragmentshaderSource);


#endif
