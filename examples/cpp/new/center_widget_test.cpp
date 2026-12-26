// Every coloured box should be in the middle of its area as soon as the page
// opens, without resizing the window first.
//   Middle of the window: Center(child, true) in red, addWidget(Center(child)) in green.
//   Top left:     a CenterWidget with its own size keeps that size.
//   Top right, bottom left, bottom right: a Center inside a Padding, Row and
//   Column takes its size from them.
#include <fern/fern.hpp>

using namespace Fern;

static const int W = 200;
static const int H = 120;

static std::shared_ptr<Widget> box(uint32_t color) {
    return Container(color, 0, 0, 60, 30);
}

int main() {
    Fern::initialize();
    int right = Fern::getWidth() - W;
    int bottom = Fern::getHeight() - H;

    Fern::setDrawCallback([=]() {
        Draw::fill(Colors::Black);
        Draw::rect(0, 0, W, H, Colors::DarkGray);
        Draw::rect(right, 0, W, H, Colors::DarkGray);
        Draw::rect(0, bottom, W, H, Colors::DarkGray);
        Draw::rect(right, bottom, W, H, Colors::DarkGray);
    });

    Center(Container(Colors::Red, 0, 0, 200, 100), true);
    addWidget(Center(Container(Colors::Green, 0, 0, 100, 50)));

    auto sized = std::make_shared<CenterWidget>(0, 0, W, H);
    sized->add(box(Colors::Yellow));
    addWidget(sized);

    auto padding = std::make_shared<PaddingWidget>(right, 0, W, H, 10, 10, 10, 10);
    padding->add(Center(box(Colors::Cyan)));
    addWidget(padding);

    auto row = std::make_shared<RowWidget>(0, bottom, W, H);
    row->add(Expanded(Center(box(Colors::Magenta))));
    addWidget(row);

    auto column = std::make_shared<ColumnWidget>(right, bottom, W, H);
    column->add(Expanded(Center(box(Colors::White))));
    addWidget(column);

    Fern::startRenderLoop();
    return 0;
}
