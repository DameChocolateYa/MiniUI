#include <glad/glad.h>

#include <renderer.h>
#include <stdlib.h>
#include <stdio.h>

GLuint mui_compile_shader(GLenum type, const char *source) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, NULL);
    glCompileShader(shader);

    int success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetShaderInfoLog(shader, 512, NULL, infoLog);
        fprintf(stderr, "Shader compilation failed: %s\n", infoLog);
        exit(EXIT_FAILURE);
    }

    return shader;
}

GLuint mui_create_shader_program(const char *vertexSource, const char *fragmentSource) {
    GLuint vertexShader = mui_compile_shader(GL_VERTEX_SHADER, vertexSource);
    GLuint fragmentShader = mui_compile_shader(GL_FRAGMENT_SHADER, fragmentSource);

    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    int success;
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        fprintf(stderr, "Shader program linking failed: %s\n", infoLog);
        exit(EXIT_FAILURE);
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return shaderProgram;
}

MUIRenderer::MUIRenderer() {
    capacity = 1024;
    count = 0;
    vertexBuffer = (MUIVertex *)malloc(capacity * sizeof(MUIVertex));
    if (!vertexBuffer) {
        fprintf(stderr, "Failed to create vertex buffer\n");
        exit(EXIT_FAILURE);
    }

    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, capacity * sizeof(MUIVertex), NULL, GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(MUIVertex), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(MUIVertex), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);
}

MUIRenderer::~MUIRenderer() {
    free(vertexBuffer);
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
}

void MUIRenderer::add_vertex(MUIVertex vertex) {
    if (count >= capacity) {
        fprintf(stderr, "Renderer overflow\n");
        return;
    }

    vertexBuffer[count++] = vertex;
}

void MUIRenderer::draw_square(float x, float y, float size, MUIVec4 color) {
    MUIVertex vertices[6] = {
        {x, y, color.x, color.y, color.z, color.w},
        {x + size, y, color.x, color.y, color.z, color.w},
        {x + size, y + size, color.x, color.y, color.z, color.w},
        {x + size, y + size, color.x, color.y, color.z, color.w},
        {x, y + size, color.x, color.y, color.z, color.w},
        {x, y, color.x, color.y, color.z, color.w}
    };

    for (int i = 0; i < 6; i++) {
        add_vertex(vertices[i]);
    }
}

void MUIRenderer::draw_rect(float x, float y, float width, float height, MUIVec4 color) {
    MUIVertex vertices[6] = {
        {x, y, color.x, color.y, color.z, color.w},
        {x + width, y, color.x, color.y, color.z, color.w},
        {x + width, y + height, color.x, color.y, color.z, color.w},
        {x + width, y + height, color.x, color.y, color.z, color.w},
        {x, y + height, color.x, color.y, color.z, color.w},
        {x, y, color.x, color.y, color.z, color.w}
    };

    for (int i = 0; i < 6; i++) {
        add_vertex(vertices[i]);
    }
}

void MUIRenderer::render() {
    if (count == 0) return;

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);

    glBufferSubData(GL_ARRAY_BUFFER, 0, count * sizeof(MUIVertex), vertexBuffer);

    glDrawArrays(GL_TRIANGLES, 0, count);

    count = 0;
}