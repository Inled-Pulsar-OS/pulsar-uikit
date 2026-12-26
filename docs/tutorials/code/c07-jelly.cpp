#include <uikit/uikit.hpp>
using namespace uikit;

int main() {
    App app("concept-jelly", "es.example.ConceptJelly");
    auto& window = app.createWindow({.title = "Jelly", .width = 560, .height = 200});

    //es: ¿Está la gelatina activa ahora? Depende del ajuste global y de "reducir movimiento" del escritorio.
    //en: Is jelly active right now? It depends on the global setting and on the desktop's "reduce motion".
    auto state = Label(reducedMotion() ? "Reduce motion is on: controls stay flat"
                                       : jellyActive() ? "Jelly is on" : "Jelly is off")
                     .secondary();

    window.setContent(
        VStack({HStack({Button("Follows the setting"),
                        Button("Always flat").jelly(false),                //es: este nunca se deforma   //en: this one never deforms
                        Button("Extra gelatin").jelly().jellyIntensity(1.5f),  //es: este, el máximo   //en: this one, the maximum
                        Toggle("Switch", true)})
                    .spacing(12),
                //es: el ajuste de un contenedor lo heredan sus hijos
                //en: a container's setting is inherited by its children
                HStack({Slider(0.4f).width(200), Checkbox("Flat group", true)}).spacing(12).jelly(false),
                state})
            .spacing(20)
            .padding(24));
    return app.run();
}
