#include <uikit/uikit.hpp>   //es: trae todo uikit   //en: brings in all of uikit
using namespace uikit;       //es: así escribimos Label y no uikit::Label   //en: so we can write Label, not uikit::Label

int main() {
    //es: Crea la aplicación. El primer nombre es interno; el segundo es el id de la app.
    //en: Create the application. The first name is internal; the second is the app id.
    App app("tutorial-hello", "es.example.TutorialHello");
    auto& window = app.createWindow({.title = "Hello", .width = 360, .height = 200});
    window.setContent(VStack({Label("Hello, world!").font(TextStyle::Title1)}).padding(24));
    return app.run();
}
