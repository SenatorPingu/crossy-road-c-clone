#ifndef SHADER_H
#define SHADER_H

#include <stdio.h>
#include <SDL.h>
#include "gl.h"

typedef struct _Shader {
    // The program ID
    GLuint ID;
} Shader;

Shader *create_shader(void);

/*!
    @brief Cette fonction utilise glUseProgram en passant par la structure Shader 
    @param s Structure shader qui sera utilisé par la suite
*/
void UseShader(Shader *s);

/*!
    @brief Cette fonction charge les programmes utilisés par les shaders via un fichier texte donné en argument
    @param filename Nom du fichier contenant le code source du shader
    @return Le code source des shaders sous le type const char*
*/
const char *LoadShaderAsString(char *filename);

/*!
*
*/
GLuint CompileShader(GLuint type, const char* source);
GLuint CreateShaderProgram(const char* vertexshaderSource, const char* fragmentshaderSource);

GLint FindUniformLocation(Shader *s, const GLchar *name);

#endif
