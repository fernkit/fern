// The digit 0 should be easy to read at every size and look different from O, 8 and 5.
#include <fern/fern.hpp>

using namespace Fern;

int main() {
    Fern::initialize();
    Fern::setDrawCallback([]() {
        Draw::fill(Colors::White);
        Draw::rect(0, 200, Fern::getWidth(), 200, Colors::DarkBlue);
    });
    for (int i = 0; i < 2; i++) {
        int y = i * 200;
        uint32_t color = i == 0 ? Colors::Black : Colors::White;
        Text(Point(20, y + 20), "0 O 8 5  100 2050", 1, color, true);
        Text(Point(20, y + 45), "0 O 8 5  100 2050", 2, color, true);
        Text(Point(20, y + 90), "0 O 8 5 100", 8, color, true);
    }
    Fern::startRenderLoop();
    return 0;
}
