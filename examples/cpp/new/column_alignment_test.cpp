// Changes a column's alignment after it has been created.
// The red, green and blue boxes should be stacked at the bottom right of the grey area.
#include <fern/fern.hpp>

using namespace Fern;

static std::shared_ptr<ContainerWidget> box(uint32_t color) {
    return Container(color, 0, 0, 80, 40);
}

void setupUI() {
    addWidget(Container(Colors::DarkGray, 50, 50, 400, 300));

    auto column = std::make_shared<ColumnWidget>(50, 50, 400, 300);
    column->add(box(Colors::Red));
    column->add(box(Colors::Green));
    column->add(box(Colors::Blue));
    column->setMainAxisAlignment(MainAxisAlignment::End);
    column->setCrossAxisAlignment(CrossAxisAlignment::End);
    addWidget(column);
}

int main() {
    Fern::initialize();
    Fern::setDrawCallback([]() { Draw::fill(Colors::Black); });
    setupUI();
    Fern::startRenderLoop();
    return 0;
}
