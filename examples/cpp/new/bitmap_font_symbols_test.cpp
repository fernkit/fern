// Every symbol in these lines should be drawn, and the cursor in the text input
// should stay right after the last character when symbols are typed.
#include <fern/fern.hpp>

using namespace Fern;

int main() {
    Fern::initialize();
    Fern::setDrawCallback([]() { Draw::fill(Colors::Black); });
    Text(Point(50, 50), "Count: 5", 3, Colors::White, true);
    Text(Point(50, 90), "50%", 3, Colors::White, true);
    Text(Point(50, 130), "Yes, it's working. Is it?", 3, Colors::White, true);
    Text(Point(50, 170), "+ - * / = ( ) . ! , : % ? '", 3, Colors::White, true);
    TextInput(TextInputPresets::Default(50, 220, 500, 40), true);
    Fern::startRenderLoop();
    return 0;
}
