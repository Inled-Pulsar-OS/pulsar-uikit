#include <uikit/uikit.hpp>
#include <cstdio>
using namespace uikit;

int main() {
    App app("concept-i18n", "es.example.ConceptI18n");
    auto& window = app.createWindow({.title = "Translations", .width = 460, .height = 280});

    //es: Estas palabras ("Open", "Cancel", "Settings") ya vienen traducidas en el catálogo de uikit.
    //en: These words ("Open", "Cancel", "Settings") already come translated in uikit's catalogue.
    //es: Los textos literales de los widgets se traducen solos, sin marcarlos.
    //en: Literal texts given to widgets are translated by themselves, with no marker.
    auto buttons = HStack({Button("Open").style(ButtonStyle::Prominent), Button("Cancel"), Button("Settings")}).spacing(8);

    //es: Un texto que construimos nosotros con datos: lo traducimos con ntr() (plurales) y marcamos .verbatim().
    //en: A text we build from data: we translate it with ntr() (plurals) and mark it .verbatim().
    const int files = 3;
    char count[128];
    std::snprintf(count, sizeof count, i18n::ntr("%d file selected", "%d files selected", files).c_str(), files);

    //es: Un dato del usuario (un nombre de archivo) NUNCA se traduce: .verbatim().
    //en: User data (a file name) is NEVER translated: .verbatim().
    auto fileName = Label("holiday-photo.png").verbatim().secondary();

    window.setContent(VStack({Label("Welcome").font(TextStyle::Title1), buttons, Label(count).verbatim(), fileName,
                              Label("Active language: " + i18n::language()).verbatim().tertiary()})
                          .spacing(12)
                          .padding(24));
    return app.run();
}
