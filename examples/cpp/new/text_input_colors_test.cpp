// Text inputs that use the default and preset colours.
// All three should be solid, with a visible border, placeholder and cursor.
#include <fern/fern.hpp>

using namespace Fern;

int main() {
    Fern::initialize();
    Fern::setDrawCallback([]() { Draw::fill(Colors::DarkBlue); });
    TextInput(TextInputConfig(50, 50, 400, 40).placeholder("Default style"), true);
    TextInput(TextInputPresets::Default(50, 120, 400, 40), true);
    TextInput(TextInputPresets::Modern(50, 190, 400, 40), true);
    Fern::startRenderLoop();
    return 0;
}
