#include "widget.h"
#include "../input.h"
#include <string>

class MUIButton : public Widget, public Clickable {
public:
    MUIButton(int x, int y, int width, int height, const std::string& label, std::function<void()> on_click = nullptr)
        : Widget(x, y, width, height), label(label), Clickable(std::move(on_click)) {};
    ~MUIButton() override;

    void draw() override;
    void handle_event(int event) override;
    void update() override;

    void _on_click(std::function<void()> on_click) {
        this->on_click = std::move(on_click);
    }
private:
    std::string label;
};