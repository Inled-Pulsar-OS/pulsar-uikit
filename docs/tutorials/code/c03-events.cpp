#include <uikit/uikit.hpp>
#include <string>
using namespace uikit;

int main() {
    App app("concept-events", "es.example.ConceptEvents");
    auto& window = app.createWindow({.title = "State and events", .width = 460, .height = 300});

    //es: ESTADO: una variable normal. Los widgets solo la muestran.
    //en: STATE: a normal variable. The widgets only display it.
    int count = 0;
    auto shown = Label("Count: 0").font(TextStyle::Title2).verbatim();
    auto log = Label("Nothing has happened yet").secondary().verbatim();

    //es: Esta función (la "receta") pone el estado en pantalla. La llamaremos desde varios eventos.
    //en: This function (the "recipe") puts the state on screen. We will call it from several events.
    auto refresh = [&count, shown] { shown.node()->setText("Count: " + std::to_string(count)); };

    //es: EVENTO 1: clic en el botón. El callback se ejecuta cada vez que ocurre.
    //en: EVENT 1: a click on the button. The callback runs every time it happens.
    auto plus = Button("+1").style(ButtonStyle::Prominent).onClick([&count, refresh, log] {
        ++count;
        refresh();
        log.node()->setText("You clicked the button");
    });

    //es: EVENTO 2: escribir en un campo de texto.
    //en: EVENT 2: typing in a text field.
    auto field = TextField("Type here").onChange([log](const std::string& text) {
        log.node()->setText("You typed: " + text);
    });

    //es: EVENTO 3: una combinación de teclas para toda la ventana (Ctrl+K). Devolver true = "yo me encargo".
    //en: EVENT 3: a key combination for the whole window (Ctrl+K). Returning true = "I handled it".
    window.onKey([&count, refresh, log](const KeyEvent& e) {
        if (e.primary() && e.key == Key::K) {
            count += 10;
            refresh();
            log.node()->setText("You pressed Ctrl+K");
            return true;
        }
        return false;
    });

    window.setContent(VStack({shown, plus, field, log, Label("Tip: press Ctrl+K").tertiary()}).spacing(12).padding(24));
    return app.run();
}
