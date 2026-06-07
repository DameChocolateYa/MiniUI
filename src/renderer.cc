#include <glad/glad.h>

#include <renderer.h>
#include <stdlib.h>
#include <stdio.h>
#include <shader.h>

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