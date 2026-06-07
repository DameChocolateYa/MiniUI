#include "widgets/widget.h"

#include "renderer.h"
#include "input.h"

Widget::Widget(int x, int y, int width, int height)
    : x(x),
      y(y),
      width(width),
      height(height),
      local_x(x),
      local_y(y) {
}

Widget::~Widget() = default;

void Widget::update_events() {
    if (!enabled) {
        hovered = false;
        pressed = false;
        return;
    }

    this->hovered = input->is_hovering_widget(this);
    this->pressed = input->is_left_button_clicked_on_widget(this);
}

void Widget::set_renderer(std::shared_ptr<MUIRenderer> renderer) {
    this->renderer = renderer;
}

void Widget::set_input(std::shared_ptr<MUIInput> input) {
    this->input = input;
}

void Widget::set_visible(bool visible) {
    this->visible = visible;
}

void Widget::set_enabled(bool enabled) {
    this->enabled = enabled;
}

void Widget::show() {
    set_visible(true);
}

void Widget::hide() {
    set_visible(false);
}

void Widget::enable() {
    set_enabled(true);
}

void Widget::disable() {
    set_enabled(false);
}

bool Widget::is_visible() const {
    return visible;
}

bool Widget::is_enabled() const {
    return enabled;
}

bool Widget::is_hovered() const {
    return hovered;
}

bool Widget::is_pressed() const {
    return pressed;
}