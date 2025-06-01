#ifndef FONTS_H
#define FONTS_H

#include <ft2build.h>
#include FT_FREETYPE_H

#include "gl.h"
#include <cglm/cglm.h>

typedef struct _Character {
    GLuint TextureID;
    ivec2 Size;
    ivec2 Bearing;
    GLuint Advance;
} Character;

Character *create_char(GLuint TextureID, FT_Face *face);
void free_char(Character *character);
float GetTextRenderWidth(Character** Characters, const char *text, float scale);

Character **create_font(const char *font_filename);
void free_Characters(Character **Characters);

#endif
