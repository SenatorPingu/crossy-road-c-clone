#include "fonts.h"

Character* create_char(unsigned int TextureID, FT_Face *face) {
    Character *new_char = (Character*) malloc(sizeof(Character));

    ivec2 vecSize = {(*face)->glyph->bitmap.width, (*face)->glyph->bitmap.rows};
    ivec2 vecBearing = {(*face)->glyph->bitmap_left, (*face)->glyph->bitmap_top};
    
    new_char->TextureID = TextureID;
    glm_ivec2_copy(vecSize, new_char->Size);
    glm_ivec2_copy(vecBearing, new_char->Bearing);
    new_char->Advance = (*face)->glyph->advance.x;

    return new_char;
}

void free_char(Character *character) {
    free(character);
}