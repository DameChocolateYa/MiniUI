#include "widgets/button.h"
#include "renderer.h"
#include "input.h"

void MUIButton::draw() {
    if (!visible) return;
    this->renderer->draw_rect(x, y, width, height, {0.2f, 0.2f, 0.2f, 1.0f});

    for (auto &child : children) {
        child->draw();
    }
}

void MUIButton::handle_event(int event) {
    // Handle button events here
}

void MUIButton::update() {
    if (!this->pressed) this->still_pressed_after_trigger = false;

    if (this->enabled && this->hovered && this->pressed && !this->still_pressed_after_trigger) {
        this->trigger();
        this->still_pressed_after_trigger = true;
    }

    for (auto &child : this->children) {
        child->x = this->x + child->local_x;
        child->y = this->y + child->local_y;
        child->update_events();
        child->update();
    }

    //this->text->render();
}

MUIButton::~MUIButton(){}