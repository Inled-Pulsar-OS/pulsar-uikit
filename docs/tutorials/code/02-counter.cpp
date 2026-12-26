//es: Tutorial 2: Un contador. Botones que cambian un número.
//en: Tutorial 2: A counter. Buttons that change a number.
#include <string>  //es: Para std::string y std::to_string.  //en: For std::string and std::to_string.

#include <uikit/uikit.hpp>

using namespace uikit;

int main() {
    App app("tutorial-counter", "es.example.TutorialCounter");
    auto& window = app.createWindow({.title = "Counter", .width = 320, .height = 220});

    //es: El ESTADO del programa: una variable normal que recuerda el número. Empieza en 0.
    //en: The STATE of the program: a normal variable that remembers the number. It starts at 0.
    int count = 0;

    //es: El texto que enseña el número. .verbatim() = "esto son datos, no lo traduzcas".
    //en: The text that shows the number. .verbatim() = "this is data, do not translate it".
    auto number = Label("0").font(TextStyle::LargeTitle).verbatim();

    //es: Una función pequeña que pone en pantalla el valor actual de count.
    //en: A small function that puts the current value of count on the screen.
    auto show = [&count, number]() mutable { number.setText(std::to_string(count)); };
    //es: [&count, number] = la lambda "se lleva" count por referencia (el original) y number por copia (otro asa al mismo texto).
    //en: [&count, number] = the lambda "takes along" count by reference (the original) and number by copy (another handle to the same text).

    //es: Cada botón recibe un callback: una función que uikit llamará cuando lo pulses.
    //en: Each button gets a callback: a function uikit will call when you press it.
    auto minus = Button("Subtract").onClick([&count, show]() mutable { --count; show(); });
    auto plus = Button("Add").style(ButtonStyle::Prominent).onClick([&count, show]() mutable { ++count; show(); });
    auto reset = Button("Reset").onClick([&count, show]() mutable { count = 0; show(); });

    //es: Colocamos todo: el número arriba; debajo, los tres botones en fila (HStack).
    //en: We arrange everything: the number on top; below it, the three buttons in a row (HStack).
    window.setContent(VStack({number, HStack({minus, plus, reset}).spacing(8)})
                          .spacing(16)
                          .align(Alignment::Center)
                          .padding(24));
    return app.run();
}
