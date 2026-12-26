//es: Tutorial 4: Conversor de unidades. Leer un número y calcular.
//en: Tutorial 4: Unit converter. Read a number and calculate.
#include <cstdio>
#include <optional>
#include <string>

#include <uikit/uikit.hpp>

using namespace uikit;

//es: --- Lógica pura: funciones normales, sin ventanas. Así se pueden probar solas. ---
//en: --- Pure logic: normal functions, no windows. That way they can be tested alone. ---

//es: Convierte texto en número. Devuelve "nada" (nullopt) si el texto no es un número válido.
//en: Turns text into a number. Returns "nothing" (nullopt) if the text is not a valid number.
std::optional<double> parseNumber(const std::string& text) {
    try {
        std::size_t used = 0;
        double v = std::stod(text, &used);  //es: stod lanza una excepción si no hay número  //en: stod throws an exception if there is no number
        if (used != text.size()) return std::nullopt;  //es: sobraron letras: "12abc" no vale  //en: leftover letters: "12abc" is not valid
        return v;
    } catch (...) {
        return std::nullopt;  //es: texto vacío o inválido  //en: empty or invalid text
    }
}

//es: Cada conversión: índice 0 = km<->millas, 1 = kg<->libras, 2 = °C<->°F.
//en: Each conversion: index 0 = km<->miles, 1 = kg<->pounds, 2 = C<->F.
double convert(int kind, double value) {
    switch (kind) {
        case 0: return value * 0.621371;
        case 1: return value * 2.204623;
        default: return value * 9.0 / 5.0 + 32.0;
    }
}

const char* fromUnit(int kind) { return kind == 0 ? "km" : kind == 1 ? "kg" : "°C"; }
const char* toUnit(int kind) { return kind == 0 ? "mi" : kind == 1 ? "lb" : "°F"; }

//es: Prepara la frase que se enseña, o un aviso amable si el número no vale.
//en: Prepares the sentence to show, or a friendly warning if the number is not valid.
std::string describe(int kind, const std::string& text) {
    if (text.empty()) return "Type a number";
    auto v = parseNumber(text);
    if (!v) return "That is not a number";
    char buf[64];
    std::snprintf(buf, sizeof buf, "%.2f %s = %.2f %s", *v, fromUnit(kind), convert(kind, *v), toUnit(kind));
    return buf;
}

#ifndef CONVERTER_NO_MAIN  //es: (un test puede incluir este archivo sin la ventana)  //en: (a test can include this file without the window)
int main() {
    App app("tutorial-converter", "es.example.TutorialConverter");
    auto& window = app.createWindow({.title = "Converter", .width = 380, .height = 240});

    int kind = 0;  //es: qué conversión está elegida  //en: which conversion is chosen
    auto input = TextField("Number").text("10");
    auto result = Label(describe(kind, "10")).font(TextStyle::Title2).verbatim();

    //es: Cuando cambia el número o la conversión, recalculamos y mostramos el resultado.
    //en: When the number or the conversion changes, we recalculate and show the result.
    auto update = [&kind, input, result]() mutable { result.setText(describe(kind, input.value())); };
    input.onChange([update](const std::string&) mutable { update(); });
    auto choice = SegmentedControl({"km - mi", "kg - lb", "C - F"}, 0).onChange([&kind, update](int i) mutable {
        kind = i;
        update();
    });

    window.setContent(VStack({choice, input, result}).spacing(14).padding(24));
    return app.run();
}
#endif
