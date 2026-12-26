#include <uikit/uikit.hpp>
using namespace uikit;

//es: Una cajita de color con texto: nos sirve para "ver" el tamaño que ocupa cada cosa.
//en: A little coloured box with text: it lets us "see" the size each thing takes.
static Label box(const char* text, Color color) {
    return Label(text).verbatim().foreground(theme().colors.onAccent).background(color).cornerRadius(8).padding(8, 14);
}

int main() {
    App app("concept-layout", "es.example.ConceptLayout");
    auto& window = app.createWindow({.title = "Layout", .width = 480, .height = 400});
    const auto& c = theme().colors;

    window.setContent(
        VStack({Label("1. A Spacer pushes things apart").secondary(),
                HStack({box("A", c.blue), Spacer(), box("B", c.orange)}),    //es: el Spacer se come el hueco libre   //en: the Spacer eats the free space

                Label("2. flex shares the free space 1 : 2").secondary(),
                HStack({box("flex 1", c.green).fillWidth().flex(1), box("flex 2", c.purple).fillWidth().flex(2)}).spacing(8),

                Label("3. Fixed size and padding").secondary(),
                HStack({box("width 120", c.red).width(120), box("padding 20", c.teal).padding(20)}).spacing(8),

                Label("4. A VStack aligned to the centre").secondary(),
                VStack({box("short", c.pink), box("a longer box", c.indigo)}).align(Alignment::Center).fillWidth()})
            .spacing(10)
            .padding(24));
    return app.run();
}
