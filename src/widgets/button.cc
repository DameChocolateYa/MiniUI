#include "widgets/button.h"
#include "renderer.h"
#include "input.h"

void MUIButton::draw() {
    if (!visible) return;
    this->renderer->draw_rect(x, y, width, height, {0.2f, 0.2f, 0.2f, 1.0f});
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
}

MUIButton::~MUIButton(){}