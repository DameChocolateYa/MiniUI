#pragma once

#include <GLFW/glfw3.h>
#include "muimath.h"

typedef struct {
    float x, y;
    float r, g, b, a;
} MUIVertex;

class MUIRenderer {
public:
    GLuint vao;
    GLuint vbo;
    GLuint shader;

    MUIVertex *vertexBuffer;
    size_t capacity;
    size_t count;

    MUIRenderer();
    ~MUIRenderer();
    void add_vertex(MUIVertex vertex);
    void render();
    void draw_square(float x, float y, float size, MUIVec4 color);
    void draw_rect(float x, float y, float width, float height, MUIVec4 color);

};

GLuint mui_compile_shader(GLenum type, const char *source);
GLuint mui_create_shader_program(const char *vertexSource, const char *fragmentSource);