#include <stdio.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stdlib.h>
#include <stdbool.h>

#include "miniui.h"
#include "muimath.h"
#include "text.h"

#define STB_TRUETYPE_IMPLEMENTATION
#include <stb_true_type.h>

const char *vertex_shader_src =
"#version 330 core\n"
"layout(location = 0) in vec2 aPos;\n"
"layout(location = 1) in vec4 aColor;\n"
"out vec4 vColor;\n"
"uniform mat4 projection;\n"
"void main() {\n"
"    gl_Position = projection * vec4(aPos, 0.0, 1.0);\n"
"    vColor = aColor;\n"
"}\n";

const char *fragment_shader_src =
"#version 330 core\n"
"in vec4 vColor;\n"
"out vec4 FragColor;\n"
"void main() {\n"
"    FragColor = vColor;\n"
"}\n";

int mui_init() {
    if (!glfwInit()) {
        fprintf(stderr, "Failed to initialize GLFW\n");
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    return 1;
}

MUIWindow::MUIWindow(int x, int y, int width, int height, const char *title) {
    this->x = x;
    this->y = y;
    this->width = width;
    this->height = height;
    this->title = title;

    GLFWwindow *window = glfwCreateWindow(width, height, title, NULL, NULL);
    if (!window) {
        fprintf(stderr, "Failed to create GLFW window instance\n");
        return;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        fprintf(stderr, "Failed to initialize GLAD\n");
        glfwDestroyWindow(window);
        return;
    }
    glViewport(0, 0, width, height);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    this->window = window;

    this->shader = mui_create_shader_program(vertex_shader_src, fragment_shader_src);
    this->renderer = std::make_shared<MUIRenderer>();
    this->input = std::make_shared<MUIInput>(this);
    for (int i = 0; i < 16; i++)
        this->projection[i] = 0.0f;

    this->projection[0] = 2.0f / width;
    this->projection[5] = -2.0f / height;
    this->projection[10] = 1.0f;
    this->projection[12] = -1.0f;
    this->projection[13] = 1.0f;
    this->projection[15] = 1.0f;
}

MUIWindow::~MUIWindow() {

    glfwMakeContextCurrent(this->window);

    glDeleteProgram(this->shader);
    glfwDestroyWindow(this->window);
}

bool MUIWindow::should_close() {
    return glfwWindowShouldClose(this->window);
}

void MUIWindow::clear(MUIVec4 color) {
    glClearColor(color.x, color.y, color.z, color.w);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void MUIWindow::update_events() {
    this->input->update(this);
    for (auto& widget : this->widgets) {
        widget->update_events();
    }
}

void MUIWindow::update() {
    if (!this || !this->shader) return;

    glUseProgram(this->shader);

    GLint projLoc = glGetUniformLocation(this->shader, "projection");
    if (projLoc != -1) {
        glUniformMatrix4fv(projLoc, 1, GL_FALSE, this->projection);
    }

    if (this->renderer && this->renderer->count > 0) {
        this->renderer->render();
    }

    for (const auto& widget : this->widgets) {
        if (widget->is_visible())
            widget->draw();
        widget->update();
    }

    glfwSwapBuffers(this->window);
    glfwPollEvents();
}

void MUIWindow::make_current() {
    glfwMakeContextCurrent(this->window);
}

void mui_terminate() {
    glfwTerminate();
}