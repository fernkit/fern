// The background should show around each slider, also while dragging.
// The last slider lies across two colours.
#include <fern/fern.hpp>

using namespace Fern;

static SliderConfig config(int y) {
    return SliderConfig(60, y, 300, 40)
        .range(0.0f, 100.0f)
        .initialValue(50.0f)
        .style(SliderStyle()
            .trackColor(Colors::Gray)
            .fillColor(Colors::Green)
            .thumbColor(Colors::Red)
            .thumbRadius(16)
            .showValue(true)
            .textColor(Colors::Black)
            .textScale(2));
}

int main() {
    Fern::initialize();
    Fern::setDrawCallback([]() {
        Draw::fill(Colors::White);
        Draw::rect(0, 120, Fern::getWidth(), 80, Colors::Yellow);
        Draw::rect(200, 200, Fern::getWidth(), 120, Colors::LightBlue);
    });
    Slider(config(40), true);
    Slider(config(140), true);
    Slider(config(240), true);
    Fern::startRenderLoop();
    return 0;
}
