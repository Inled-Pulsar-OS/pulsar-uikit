#include <uikit/uikit.hpp>
using namespace uikit;

int main() {
    App app("concept-glass", "es.example.ConceptGlass");
    auto& window = app.createWindow({.title = "Liquid Glass", .width = 520, .height = 340});

    //es: El FONDO: un dibujo con colores y rayas. El cristal necesita algo que "doblar" detrás de él.
    //en: The BACKGROUND: a drawing with colours and stripes. Glass needs something to "bend" behind it.
    auto backdrop = Canvas([](Painter& p, const Rect& r) {
        const auto& c = theme().colors;
        p.fillLinearGradient(r, 0, c.blue, c.pink, {r.x, r.y}, {r.x + r.width, r.y + r.height});
        for (float x = r.x; x < r.x + r.width; x += 28) p.fillRect({x, r.y, 10, r.height}, Color::hex(0xFFFFFF).withAlpha(0.35f));
    });

    //es: La TARJETA: un VStack con material Glass de fondo. Solo decimos "cristal"; la librería hace el resto.
    //en: The CARD: a VStack with a Glass material as its background. We only say "glass"; the library does the rest.
    auto card = VStack({Label("Now playing").font(TextStyle::Headline),
                        Label("Track name").secondary(),
                        Button("Play").style(ButtonStyle::Glass)})   //es: un botón de cristal   //en: a glass button
                    .spacing(8)
                    .padding(20)
                    .background(Material::Glass)
                    .cornerRadius(22);

    //es: ZStack = capas una encima de otra: primero el fondo, encima la tarjeta, centrada.
    //en: ZStack = layers on top of each other: the background first, the card above, centred.
    window.setContent(ZStack({backdrop, card}).align(Alignment::Center));
    return app.run();
}
