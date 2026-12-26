//es: Tutorial 1: Hola, mundo. Una ventana con un texto.
//en: Tutorial 1: Hello, world. A window with some text.
#include <uikit/uikit.hpp>  //es: Trae todo uikit: ventanas, botones, textos...  //en: Brings in all of uikit: windows, buttons, text...

using namespace uikit;  //es: Así escribimos Label y no uikit::Label.  //en: So we can write Label instead of uikit::Label.

int main() {  //es: Todo programa en C++ empieza aquí.  //en: Every C++ program starts here.
    //es: La App es el "director de orquesta": guarda las ventanas y atiende al usuario.
    //en: The App is the "conductor": it keeps the windows and listens to the user.
    App app("tutorial-hello", "es.example.TutorialHello");

    //es: Pedimos una ventana: título y tamaño en puntos. Nos devuelve una referencia (&) a ella.
    //en: We ask for a window: title and size in points. We get back a reference (&) to it.
    auto& window = app.createWindow({.title = "Hello", .width = 360, .height = 200});

    //es: Contenido: una pila vertical con un texto grande, con 24 puntos de margen alrededor.
    //en: Content: a vertical stack with one big text, with 24 points of margin around it.
    window.setContent(VStack({Label("Hello, world!").font(TextStyle::Title1)}).padding(24));

    return app.run();  //es: Abre la ventana y espera hasta que la cierres. Devuelve 0 si todo fue bien.  //en: Opens the window and waits until you close it. Returns 0 if all went well.
}
