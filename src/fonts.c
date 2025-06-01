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

Character **create_font(const char *font_filename) {
    FT_Library ft;
    if (FT_Init_FreeType(&ft)) {
        printf("ERROR::FREETYPE: Could not init FreeType Library\n");
    }

    FT_Face face;
    if (FT_New_Face(ft, font_filename, 0, &face)) {
        printf("ERROR::FREETYPE: Failed to load font\n");
    }

    FT_Set_Pixel_Sizes(face, 0, 52);

    if (FT_Load_Char(face, 'X', FT_LOAD_RENDER)) {
        printf("ERROR::FREETYPE: Failed to load Glyph\n");
    }

    // Création d'une liste
    int nbOfGlyphs = 128;
    Character **new_font = (Character**) malloc(nbOfGlyphs * sizeof(Character*));

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    for (unsigned char c = 0; c < nbOfGlyphs; c++) {
        // Chargement char glyph
        if (FT_Load_Char(face, c, FT_LOAD_RENDER)) {
            printf("ERROR::FREETYPE: Failed to load Glyph\n");
            continue;
        }

        // Génération de la texture
        GLuint texture;
        glGenTextures(1, &texture);
        glBindTexture(GL_TEXTURE_2D, texture);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RED,
                    face->glyph->bitmap.width, face->glyph->bitmap.rows,
                    0, GL_RED, GL_UNSIGNED_BYTE, face->glyph->bitmap.buffer);
        
        // Initialisation des options de texture
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        Character* new_char = create_char(texture, &face); // A compléter dans le .h
        new_font[c] = new_char;
    }

    // On a fini, on nettoie
    FT_Done_Face(face);
    FT_Done_FreeType(ft);

    return new_font;
}

void free_Characters(Character **Characters) {
    for (int i = 0; i < 128; i++) {
        free_char(Characters[i]);
    }
    
    free(Characters);
}
