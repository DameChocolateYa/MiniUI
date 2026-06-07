#pragma once

#include <functional>

#include "miniui.h"
#include "muimath.h"

class MUIWindow;

class Clickable {
public:
    std::function<void()> on_click; 

    Clickable() = default;
    explicit Clickable(std::function<void()> on_click) : on_click(std::move(on_click)) {}

    void trigger() {
        if (on_click) on_click();
    }
};

class MUIInput {
public:
    MUIInput(MUIWindow *window);
    ~MUIInput();

    void update(MUIWindow *window);

    MUIVec2 get_mouse_position();
    double get_mouse_x();
    double get_mouse_y();
    bool is_left_button_clicked();
    bool is_right_button_clicked();
    bool is_middle_button_clicked();
    bool is_in_motion();

    bool is_hovering_widget(Widget *widget) {
        double mouse_x = this->get_mouse_x();
        double mouse_y = this->get_mouse_y();

        return mouse_x >= widget->x && mouse_x <= widget->x + widget->width &&
               mouse_y >= widget->y && mouse_y <= widget->y + widget->height;
    }

    bool is_left_button_clicked_on_widget(Widget *widget) {
        return is_hovering_widget(widget) && is_left_button_clicked();
    }

private:
    double x, y;
    bool left_button_clicked, right_button_clicked, middle_button_clicked;
    bool in_motion;
};