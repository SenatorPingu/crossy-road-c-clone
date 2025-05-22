#include "shader.h"

Shader *create_shader(void) {
    Shader *new_shader = (Shader*) malloc(sizeof(Shader));
    new_shader->ID = (GLuint) 0;
    return new_shader;
}

void destroy_shader(Shader* s) {
    free(s);
}

void UseShader(Shader *s) {
    glUseProgram(s->ID);
}

const char *LoadShaderAsString(char *filename) {
    // Ouverture du fichier et vérification
    FILE *f = fopen(filename, "r");
    if (!f) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error when opening a file for a shader : %s", SDL_GetError());
    }

    // Lecture du fichier
    fseek(f, 0, SEEK_END); // 0 octet à partir de la fin
    int length = ftell(f);
    fseek(f, 0, SEEK_SET); // Retour au début

    char *buffer = (char *) malloc((length+1)*sizeof(char));
    size_t read_size = fread(buffer, 1, length, f);
    buffer[read_size] = '\0';

    // Fermeture du fichier et vérification
    if (fclose(f)) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error when closing a file for a shader : %s", SDL_GetError());
    }

    // Retour
    return (const char *) buffer; // Ne pas oublier de libérer après utilisation !
}

GLuint CompileShader(GLuint type, const char* source) {
    GLuint shaderObject;
    
    if (type == GL_VERTEX_SHADER) {
        shaderObject = glCreateShader(GL_VERTEX_SHADER);
    } else if (type == GL_FRAGMENT_SHADER) {
        shaderObject = glCreateShader(GL_FRAGMENT_SHADER);
    } else {
        // Cas supplémentaire
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in CompileShader with invalid type : %s", SDL_GetError());
        exit(-1);
    }

    glShaderSource(shaderObject, 1, &source, NULL);
    glCompileShader(shaderObject);

    GLint success;
    glGetShaderiv(shaderObject, GL_COMPILE_STATUS, &success);
    if (success == GL_FALSE) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in shaderObject compilation: %s", SDL_GetError());
        exit(-1);
    }

    return shaderObject;
}

void CreateShaderProgram(Shader *s, const char* vertexshaderSource, const char* fragmentshaderSource) {
    GLuint programObject = glCreateProgram();

    // Compilation des shaders
    GLuint vertexShader = CompileShader(GL_VERTEX_SHADER, vertexshaderSource);
    GLuint fragmentShader = CompileShader(GL_FRAGMENT_SHADER, fragmentshaderSource);

    glAttachShader(programObject, vertexShader);
    glAttachShader(programObject, fragmentShader);
    glLinkProgram(programObject);

    // Validation
    glValidateProgram(programObject);

    GLint success;
    glGetProgramiv(programObject, GL_LINK_STATUS, &success);
    if (success == GL_FALSE) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error when linking shader to program: %s", SDL_GetError());
        exit(-1);
    } else {
        printf("Success!\n");
    }

    // Suppression - Libération
    glDetachShader(programObject, vertexShader);
    glDetachShader(programObject, fragmentShader);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    s->ID = programObject;
}

GLint FindUniformLocation(Shader *s, const GLchar *name) {
    GLint location = glGetUniformLocation(s->ID, name);
    if (location < 0) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error while trying to get a location for the uniform %s : %s", name, SDL_GetError());
    }

    return location;
}