#pragma once

#include <memory>

class MUIRenderer;
class MUIInput;

class Widget {
public:
    int x, y, width, height;

    bool visible = true;
    bool enabled = true;

    bool hovered = false;
    bool pressed = false;

    Widget(int x, int y, int width, int height);
    virtual ~Widget();

    virtual void draw() = 0;
    virtual void update() = 0;
    virtual void update_events();
    virtual void handle_event(int event) = 0;

    void set_renderer(std::shared_ptr<MUIRenderer> renderer);
    void set_input(std::shared_ptr<MUIInput> input);

    void set_visible(bool visible);
    void set_enabled(bool enabled);

    void show();
    void hide();

    void enable();
    void disable();

    bool is_visible() const;
    bool is_enabled() const;

    bool is_hovered() const;
    bool is_pressed() const;

protected:
    std::shared_ptr<MUIRenderer> renderer;
    std::shared_ptr<MUIInput> input;

    bool still_pressed_after_trigger = false;
};