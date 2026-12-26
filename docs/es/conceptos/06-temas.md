# Temas: colores y tipos de letra

**Qué vas a entender:** por qué tu app cambia sola de claro a oscuro, y cómo usar los colores del sistema en vez de inventarte los tuyos.

## El tema es una "hoja de estilo" viva

Un [tema](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABtema%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[theme|tema]]--> es el conjunto de colores, tamaños y tipos de letra que usan todos los widgets. Piensa en el uniforme de un equipo: si todos llevan el mismo, el equipo se ve coherente, y si el club cambia de uniforme, cambia para todos a la vez.

Tu app sigue por defecto lo que el usuario haya elegido en su escritorio:

* **Apariencia** ([apariencia](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABapariencia%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[appearance|apariencia]]-->): claro u oscuro ([modo oscuro](https://www.google.com/search?udm=50&q=No%20soy%20experto%3A%20%C2%BFqu%C3%A9%20es%20%C2%ABmodo%20oscuro%C2%BB%20en%20el%20mundo%20de%20las%20aplicaciones%20de%20escritorio%20y%20los%20gr%C3%A1ficos%3F%20Cu%C3%A9ntamelo%20con%20una%20analog%C3%ADa%20sencilla. "Explícamelo con la IA de Google (AI Mode)")<!--[[dark-mode|modo oscuro]]-->). Cambia en vivo, sin reiniciar la app.
* **Color de acento** ([color de acento](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABcolor%20de%20acento%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[accent-color|color de acento]]-->): el color de los botones principales, selecciones, interruptores activados...

Con código puedes forzarlo: `app.setAppearanceMode(AppearanceMode::Dark)` (o `Light`, o `System`, que es el valor por defecto).

## Usa los colores del tema

`theme()` te da el tema **actual**. Dentro, `theme().colors` tiene colores con nombre por su **función**, no por su tono: `accent`, `label` (texto), `windowBackground`, `separator`, y una paleta (`red`, `green`, `blue`...).

¿Por qué no escribir `Color::hex(0x333333)` y ya? Porque ese gris oscuro sobre un fondo oscuro es invisible. `theme().colors.label` **cambia solo** a blanco o negro según la apariencia. Regla: no pongas colores "a mano" para el texto y los fondos; pide los del tema.

## Tipos de letra: la escala de estilos

En vez de decir "tamaño 17", dices qué *papel* juega el texto: `LargeTitle`, `Title1`, `Headline`, `Body` (el normal), `Caption` (pequeño)... y el tema decide el tamaño y el grosor (`.font(TextStyle::Title1)`). Si hace falta variar: `theme().font(TextStyle::Body).withSize(24).withWeight(FontWeight::Bold)`. La letra incluida es Inter; puedes registrar otras (mira la referencia).

## El código

<!-- example: docs/tutorials/code/c06-theme.cpp -->
```cpp
#include <uikit/uikit.hpp>
using namespace uikit;

int main() {
    App app("concept-theme", "es.example.ConceptTheme");
    auto& window = app.createWindow({.title = "Themes", .width = 520, .height = 340});

    // theme() devuelve los colores y tamaños ACTUALES. Cambian solos con claro/oscuro y con el acento.
    const Theme& t = theme();

    std::vector<Element> swatches;
    for (auto [name, color] : {std::pair{"accent", t.colors.accent}, {"red", t.colors.red}, {"green", t.colors.green},
                               {"purple", t.colors.purple}})
        swatches.push_back(Label(name).verbatim().foreground(t.colors.onAccent).background(color).cornerRadius(8).padding(8, 12));

    window.setContent(
        VStack({Label("Large title").font(TextStyle::LargeTitle),  // la escala de tipos
                Label("Headline").font(TextStyle::Headline),
                Label("Body: the default size"),
                Label("Caption, in secondary colour").font(TextStyle::Caption).secondary(),
                HStack(swatches).spacing(6),  // colores del tema, no inventados
                HStack({Button("Light").onClick([&app] { app.setAppearanceMode(AppearanceMode::Light); }),
                        Button("Dark").onClick([&app] { app.setAppearanceMode(AppearanceMode::Dark); }),
                        Button("Follow the system").onClick([&app] { app.setAppearanceMode(AppearanceMode::System); })})
                    .spacing(8)})
            .spacing(10)
            .padding(24));
    return app.run();
}
```

![El programa en modo oscuro: escala de estilos de texto, muestras de color y botones Light, Dark y Follow the system](../../images/tutorials/c06-theme.png)

Pulsa **Light** y **Dark**: toda la ventana cambia, incluidas las muestras de color (el tema se actualiza a sí mismo). Para ver cada apariencia sin tocar tu escritorio, ejecuta con `UIKIT_APPEARANCE=light` o `dark` (una [variable de entorno](https://www.google.com/search?udm=50&q=Soy%20principiante%20y%20uso%20Linux%20%28Arch%20o%20Debian%29.%20Expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABvariable%20de%20entorno%C2%BB%2C%20para%20qu%C3%A9%20sirve%20al%20programar%20y%20c%C3%B3mo%20se%20usa%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[environment-variable|variable de entorno]]-->, un ajuste que le pasas al programa al arrancarlo).

## Referencia

[Theme, colours and fonts](../../theming.md) (inglés). Para materiales de cristal, lee [Liquid Glass](08-liquid-glass.md).

## Prueba a cambiar

Añade bajo el `Label("Body...")` un texto grande, en negrita y rojo del tema:

```cpp
Label("Custom").font(t.font(TextStyle::Body).withSize(24).withWeight(FontWeight::Bold)).foreground(t.colors.red),
```

(fragmento; probado en el programa.) Y arráncalo con `UIKIT_APPEARANCE=light ./tutorial-c06-theme` para ver la versión clara.

---
[Anterior: animación](05-animacion.md) · [Índice](../README.md) · Siguiente: [Jelly](07-jelly.md)
