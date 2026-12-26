#include <uikit/uikit.hpp>
using namespace uikit;

int main() {
    App app("concept-tree", "es.example.ConceptTree");
    auto& window = app.createWindow({.title = "The widget tree", .width = 420, .height = 200});

    //es: Guardamos el Label en una variable: es nuestro "mando a distancia" para cambiarlo luego.
    //en: We keep the Label in a variable: it is our "remote control" to change it later.
    auto title = Label("I am a Label inside a VStack").font(TextStyle::Title3);

    //es: Un botón cuyo callback cambia el texto del Label (a través de node()).
    //en: A button whose callback changes the Label's text (through node()).
    auto button = Button("Change the text").onClick([title] { title.node()->setText("The same Label, new text"); });

    //es: Las ramas del árbol: una VStack con tres hijos, y uno de ellos es otra HStack con dos hijos.
    //en: The branches of the tree: a VStack with three children, one of which is an HStack with two children.
    window.setContent(VStack({title,
                              HStack({Label("left").secondary(), Label("right").secondary()}).spacing(16),
                              button})
                          .spacing(14)
                          .padding(24));
    return app.run();
}
