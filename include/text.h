#pragma once

#include "miniui.h"
#include "muimath.h"
#include <string>
#include <vector>
#include <fstream>
#include "stb_true_type.h"
#include "shader.h"
#include <unordered_map>

extern std::vector<unsigned char> default_font_buffer;
extern GLuint text_shader;

extern const char *vertex_shader;

extern const char *fragment_shader;

struct Glyph {
    float u0, v0, u1, v1;
    float advance;
    float xoff, yoff;
    float w, h;
};

class FontAtlas {
public:
    GLuint texture;
    std::unordered_map<char, Glyph> glyphs;

    FontAtlas(const std::vector<unsigned char>& fontBuffer) {

        stbtt_fontinfo font;
        stbtt_InitFont(&font, fontBuffer.data(),
            stbtt_GetFontOffsetForIndex(fontBuffer.data(), 0));

        const int atlasW = 512;
        const int atlasH = 512;

        unsigned char bitmap[atlasW * atlasH];

        stbtt_bakedchar cdata[96];

        stbtt_BakeFontBitmap(
            fontBuffer.data(),
            0,
            32.0f,
            bitmap,
            atlasW,
            atlasH,
            32,
            96,
            cdata
        );

        glGenTextures(1, &texture);
        glBindTexture(GL_TEXTURE_2D, texture);

        glTexImage2D(GL_TEXTURE_2D, 0, GL_RED,
            atlasW, atlasH, 0,
            GL_RED, GL_UNSIGNED_BYTE,
            bitmap);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        for (int i = 0; i < 96; i++) {
            stbtt_bakedchar &b = cdata[i];

            char c = (char)(i + 32);

            glyphs[c] = {
                b.x0 / 512.0f, b.y0 / 512.0f,
                b.x1 / 512.0f, b.y1 / 512.0f,
                b.xadvance,
                b.xoff, b.yoff,
                32, 32
            };
        }
    }

    Glyph get(char c) {
        return glyphs[c];
    }
};

namespace Text {
    std::vector<unsigned char> load_font(const char* path);
    GLuint create_char_texture(stbtt_fontinfo& font, char c);
}

extern FontAtlas *default_font;

class MUIText {
public:
    MUIText(const std::string &text, MUIVec4 color, MUIVec2 pos, double scale) {
        this->src = text;
        this->color = color;
        this->pos = pos;
        this->scale = scale;
    }

    void render(MUIRenderer &renderer, FontAtlas &font, GLuint shader);

private:
    std::string src;
    MUIVec4 color;
    MUIVec2 pos;
    double scale;
};