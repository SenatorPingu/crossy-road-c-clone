#include "fonts.h"

Character* create_char(GLuint TextureID, FT_Face *face) {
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

float GetTextRenderWidth(Character** Characters, const char *text, float scale) {
    float totWidth = 0.0f;
    
    while (*text != '\0') {
        Character *ch = Characters[(int) *text];
        totWidth += (ch->Advance >> 6) * scale;
        text++;
    }

    return totWidth;
}

void free_Characters(Character **Characters) {
    int sizeOfChs = sizeof(Characters)/sizeof(Character);
    printf("Bonsoir : %d\n", sizeOfChs);

    for (int i = 0; i < sizeOfChs; i++) {
        free_char(Characters[i]);
    }
    
    free(Characters);
}