#pragma once

#include <memory>
#include <vector>

class MUIRenderer;
class MUIInput;

class Widget : public std::enable_shared_from_this<Widget> {
public:
    int x, y, width, height;
    int local_x, local_y; // Position relative to parent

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

    template<typename T, typename... Args>
    T* add_child(Args&&... args) {
        auto child = std::make_shared<T>(std::forward<Args>(args)...);

        child->set_renderer(renderer);
        child->set_input(input);

        child->parent = weak_from_this();

        T* ptr = child.get();

        children.push_back(child);

        return ptr;
    }

protected:
    std::shared_ptr<MUIRenderer> renderer;
    std::shared_ptr<MUIInput> input;

    std::weak_ptr<Widget> parent;
    std::vector<std::shared_ptr<Widget>> children;

    bool still_pressed_after_trigger = false;
};