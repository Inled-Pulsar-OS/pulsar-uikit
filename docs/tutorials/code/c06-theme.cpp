#include <uikit/uikit.hpp>
using namespace uikit;

int main() {
    App app("concept-theme", "es.example.ConceptTheme");
    auto& window = app.createWindow({.title = "Themes", .width = 520, .height = 340});

    //es: theme() devuelve los colores y tamaños ACTUALES. Cambian solos con claro/oscuro y con el acento.
    //en: theme() returns the CURRENT colours and sizes. They change by themselves with light/dark and the accent.
    const Theme& t = theme();

    std::vector<Element> swatches;
    for (auto [name, color] : {std::pair{"accent", t.colors.accent}, {"red", t.colors.red}, {"green", t.colors.green},
                               {"purple", t.colors.purple}})
        swatches.push_back(Label(name).verbatim().foreground(t.colors.onAccent).background(color).cornerRadius(8).padding(8, 12));

    window.setContent(
        VStack({Label("Large title").font(TextStyle::LargeTitle),      //es: la escala de tipos   //en: the type scale
                Label("Headline").font(TextStyle::Headline),
                Label("Body: the default size"),
                Label("Caption, in secondary colour").font(TextStyle::Caption).secondary(),
                HStack(swatches).spacing(6),                              //es: colores del tema, no inventados   //en: theme colours, not made up
                HStack({Button("Light").onClick([&app] { app.setAppearanceMode(AppearanceMode::Light); }),
                        Button("Dark").onClick([&app] { app.setAppearanceMode(AppearanceMode::Dark); }),
                        Button("Follow the system").onClick([&app] { app.setAppearanceMode(AppearanceMode::System); })})
                    .spacing(8)})
            .spacing(10)
            .padding(24));
    return app.run();
}
