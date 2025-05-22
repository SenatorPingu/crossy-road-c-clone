#ifndef FONTS_H
#define FONTS_H

#include <ft2build.h>
#include FT_FREETYPE_H

#include "gl.h"
#include <cglm/cglm.h>

typedef struct _Character {
    unsigned int TextureID;
    ivec2 Size;
    ivec2 Bearing;
    unsigned int Advance;
} Character;

Character* create_char(char *biduleARAJOUTER);

#endif
