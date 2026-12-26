# Liquid Glass: el cristal líquido

**Qué vas a entender:** qué es un "material", cómo se consigue el efecto de cristal y cómo lo usas con una sola línea.

## Un material, no un color

Si miras a través de un cristal esmerilado de una ducha, ves formas borrosas de lo que hay detrás. Un [material](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABmaterial%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[material|material]]--> es un "tipo de cristal" que la librería sabe dibujar. Tú no dibujas el cristal: pides un material y el tema decide cómo se pinta (según claro/oscuro, y según el ajuste del usuario). El conjunto de efectos se llama [Liquid Glass](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABLiquid%20Glass%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[liquid-glass|Liquid Glass]]-->.

Qué hace por dentro, en lenguaje de andar por casa:

1. **Desenfoque** ([desenfoque](https://www.google.com/search?udm=50&q=No%20soy%20experto%3A%20%C2%BFqu%C3%A9%20es%20%C2%ABdesenfoque%C2%BB%20en%20el%20mundo%20de%20las%20aplicaciones%20de%20escritorio%20y%20los%20gr%C3%A1ficos%3F%20Cu%C3%A9ntamelo%20con%20una%20analog%C3%ADa%20sencilla. "Explícamelo con la IA de Google (AI Mode)")<!--[[blur|desenfoque]]-->): toma lo que hay detrás del cristal y lo difumina (el esmerilado).
2. **Tinte**: le pone un velo de color encima, para que el texto se lea.
3. **Lente** ([refracción](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20la%20refracci%C3%B3n%20de%20la%20luz%20y%20c%C3%B3mo%20la%20imita%20un%20efecto%20de%20cristal%20l%C3%ADquido%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20cotidiana. "Explícamelo con la IA de Google (AI Mode)")<!--[[refraction|refracción]]-->): en el **borde** del cristal el fondo se curva, como en el borde de una gota de agua o una lupa. Eso da la sensación de grosor.
4. **Brillo del borde**: una línea fina de luz, más fuerte donde el borde mira a la luz.

Todo ocurre en la tarjeta gráfica ([GPU](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABGPU%C2%BB%20en%20el%20escritorio%20de%20Linux%20y%20en%20las%20aplicaciones%20gr%C3%A1ficas%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20sin%20jerga. "Explícamelo con la IA de Google (AI Mode)")<!--[[gpu|GPU]]-->) y solo donde hay cristal.

## Los materiales

| Material | Para qué |
|---|---|
| `Sidebar` | barra lateral |
| `Titlebar` | barra de título/herramientas |
| `Popover` | ventanitas emergentes y avisos |
| `Menu` | [menús](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABmen%C3%BA%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[menu|menús]]--> |
| `Glass` | cristal normal: tarjetas, grupos de botones |
| `GlassClear` | casi sin desenfoque, para fotos y vídeo |
| `Knob` | la bolita de interruptores y deslizadores |

Los widgets de serie ya los usan solos (barra lateral, menús, interruptores...). Tú solo los pides para tus propias piezas:

```cpp
auto card = VStack({...}).padding(20).background(Material::Glass).cornerRadius(22);   // fragmento
auto fab  = Button("Play").style(ButtonStyle::Glass);                                  // botón de cristal
```

## El código

<!-- example: docs/tutorials/code/c08-glass.cpp -->
```cpp
#include <uikit/uikit.hpp>
using namespace uikit;

int main() {
    App app("concept-glass", "es.example.ConceptGlass");
    auto& window = app.createWindow({.title = "Liquid Glass", .width = 520, .height = 340});

    // El FONDO: un dibujo con colores y rayas. El cristal necesita algo que "doblar" detrás de él.
    auto backdrop = Canvas([](Painter& p, const Rect& r) {
        const auto& c = theme().colors;
        p.fillLinearGradient(r, 0, c.blue, c.pink, {r.x, r.y}, {r.x + r.width, r.y + r.height});
        for (float x = r.x; x < r.x + r.width; x += 28) p.fillRect({x, r.y, 10, r.height}, Color::hex(0xFFFFFF).withAlpha(0.35f));
    });

    // La TARJETA: un VStack con material Glass de fondo. Solo decimos "cristal"; la librería hace el resto.
    auto card = VStack({Label("Now playing").font(TextStyle::Headline),
                        Label("Track name").secondary(),
                        Button("Play").style(ButtonStyle::Glass)})  // un botón de cristal
                    .spacing(8)
                    .padding(20)
                    .background(Material::Glass)
                    .cornerRadius(22);

    // ZStack = capas una encima de otra: primero el fondo, encima la tarjeta, centrada.
    window.setContent(ZStack({backdrop, card}).align(Alignment::Center));
    return app.run();
}
```

![Una tarjeta de cristal con un botón sobre un fondo de degradado azul-rosa con rayas](../../images/tutorials/c08-glass.png)

Mira el borde de la tarjeta: las rayas se curvan al acercarse al borde y el interior está difuminado. Dos reglas de uso:

* **El cristal necesita contenido detrás** (una foto, filas que se desplazan, un vídeo). Sobre un fondo liso no hay nada que doblar y parece un rectángulo cualquiera. Por eso el ejemplo dibuja rayas.
* **No pongas cristal sobre cristal.** Usa `Glass` para el contenedor y colores lisos dentro.

## Apagarlo

El usuario puede apagar Liquid Glass (Ajustes > Apariencia). Entonces los materiales se dibujan con el estilo clásico: un desenfoque translúcido sin lente. Tú no haces nada. Para probar: `UIKIT_LIQUID_GLASS=off` y `on`; y `UIKIT_NO_TRANSPARENCY=1` lo vuelve todo sólido (para quien prefiere menos transparencias).

Si quieres que *toda tu ventana* sea translúcida mostrando el escritorio detrás, es otra cosa: `WindowOptions{.backgroundBlur = true, .backgroundOpacity = 0.6}` (lo hace el [compositor](https://www.google.com/search?udm=50&q=No%20soy%20experto%3A%20%C2%BFqu%C3%A9%20es%20%C2%ABcompositor%C2%BB%20en%20el%20mundo%20de%20las%20aplicaciones%20de%20escritorio%20y%20los%20gr%C3%A1ficos%3F%20Cu%C3%A9ntamelo%20con%20una%20analog%C3%ADa%20sencilla. "Explícamelo con la IA de Google (AI Mode)")<!--[[compositor|compositor]]--> del escritorio, si lo soporta).

## Referencia

[Liquid Glass](../../liquid-glass.md): cada campo de `MaterialStyle`, el modelo de la lente y el rendimiento (inglés).

## Prueba a cambiar

* `Material::Glass` → `Material::GlassClear` y `cornerRadius(22)` → `cornerRadius(40)`: cristal casi transparente y más redondeado. (Probado.)
* Arranca con `UIKIT_LIQUID_GLASS=off ./tutorial-c08-glass` y compara los bordes: pierden la lente. (Probado en sesión aislada.)

---
[Anterior: jelly](07-jelly.md) · [Índice](../README.md) · Siguiente: [Traducciones](09-traducciones.md)
