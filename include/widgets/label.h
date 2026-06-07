/*#include "widget.h"
#include "../text.h"ç

#include <memory>

class MUILabel : public Widget {
public:
    MUILabel(const std::string& label, int x, int y, int width, int height) :
    Widget(x, y, width, height) {
        this->src = label;
        this->text = std::make_unique<MUIText>(this->src, (MUIVec4){0.0, 0.0, 0.0, 1.0}, (MUIVec2){x, y}, 20);
    }
    ~MUILabel();

    void draw() override;
    void handle_event(int event) override;
    void update() override;

private:
    std::unique_ptr<MUIText> text;

    std::string src;
};*/