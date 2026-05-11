#include "input.h"

MUIInput::MUIInput(MUIWindow *window) {
    glfwGetCursorPos(window->window, &this->x, &this->y);
    this->left_button_clicked = false;
    this->right_button_clicked = false;
    this->middle_button_clicked = false;
    this->in_motion = false;
}

MUIInput::~MUIInput(){}

void MUIInput::update(MUIWindow *window) {
    double prev_x = this->x;
    double prev_y = this->y;

    glfwGetCursorPos(window->window, &this->x, &this->y);
    this->left_button_clicked = glfwGetMouseButton(window->window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
    this->right_button_clicked = glfwGetMouseButton(window->window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS;
    this->middle_button_clicked = glfwGetMouseButton(window->window, GLFW_MOUSE_BUTTON_MIDDLE) == GLFW_PRESS;

    if (prev_x != this->x || prev_y != this->y)
        this->in_motion = true;
    else
        this->in_motion = false;
}

MUIVec2 MUIInput::get_mouse_position() {
    return MUIVec2(this->x, this->y);
}

double MUIInput::get_mouse_x() {
    return this->x;
}

double MUIInput::get_mouse_y() {
    return this->y;
}

bool MUIInput::is_left_button_clicked() {
    return this->left_button_clicked;
}

bool MUIInput::is_right_button_clicked() {
    return this->right_button_clicked;
}

bool MUIInput::is_middle_button_clicked() {
    return this->middle_button_clicked;
}

bool MUIInput::is_in_motion() {
    return this->in_motion;
}