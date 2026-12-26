#include <uikit/uikit.hpp>
using namespace uikit;

int main() {
    App app("tutorial-hello", "es.example.TutorialHello");
    auto& window = app.createWindow({.title = "Hello", .width = 360, .height = 200});
    window.setContent(VStack({Label("Hello, world!").font(TextStyle::Title1)}).padding(24));
    return app.run();
}
