#pragma once

#include <GLFW/glfw3.h>
#include <memory>
#include <vector>

#include "muimath.h"
#include "renderer.h"
#include "widgets/widget.h"
#include "input.h"

class MUIInput;
class Widget;

class MUIWindow {
public:
    int x, y, width, height;
    const char *title;
    GLFWwindow *window;

    GLuint shader;
    std::shared_ptr<MUIRenderer> renderer;
    float projection[16];

    std::shared_ptr<MUIInput> input;

    MUIWindow(int x, int y, int width, int height, const char *title);
    ~MUIWindow();
    bool should_close();
    void clear(MUIVec4 color);
    void update_events();
    void update();

    void make_current();

    template<typename T, typename... Args>
    T *add_widget(Args&&... args) {
        auto widget = std::make_unique<T>(std::forward<Args>(args)...);
        widget->set_renderer(this->renderer);
        widget->set_input(this->input);
        T *ptr = widget.get();

        widgets.push_back(std::move(widget));
        return ptr;
    }
private:
    std::vector<std::shared_ptr<Widget>> widgets;
};

int mui_init();
void mui_terminate();