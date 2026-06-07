#pragma once

#include <GLFW/glfw3.h>
#include <iostream>

GLuint mui_compile_shader(GLenum type, const char *source);

GLuint mui_create_shader_program(const char *vertexSource, const char *fragmentSource);