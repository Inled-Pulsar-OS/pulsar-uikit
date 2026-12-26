# Tutorial 8: Tema, color de acento, jelly y animación

**Qué conseguirás:** una app que cambia entre claro y oscuro, elige su color de acento, juega con el efecto *jelly* (la
gelatina) y tiene una animación propia. Es la forma de hacer que tu app se sienta **viva** y a la vez respete lo que
el usuario ha elegido en su escritorio.

| Modo oscuro | Modo claro |
|---|---|
| ![La ventana en modo oscuro](../../images/tutorials/08-theme-dark.png) | ![La ventana en modo claro](../../images/tutorials/08-theme-light.png) |

## 1. Objetivo

Una ventana con cuatro bloques: apariencia (claro/oscuro/sistema), color de acento (8 botones), jelly (un botón
"gelatinoso" con interruptor e intensidad) y una animación (un círculo que reacciona al puntero).

## 2. Conceptos nuevos

* Un [tema](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABtema%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[theme|tema]]--> es el conjunto de colores, tipos de letra y medidas que usan todos los widgets. Si usas los colores del tema
  (`theme().colors.accent`) en vez de inventarte los tuyos, tu app se adapta sola.
* La [apariencia](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABapariencia%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[appearance|apariencia]]--> es claro u oscuro. Con `System` la app **sigue** lo que el usuario haya elegido en el escritorio, incluso
  mientras la app está abierta. Se guarda en los [ajustes](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABajustes%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[settings|ajustes]]--> de la app.
* El [color de acento](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABcolor%20de%20acento%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[accent-color|color de acento]]--> es el color "de énfasis" (botón principal, interruptores, selección). `accentChoices()` te da
  una paleta de 8 colores con nombre.
* [Jelly](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABjelly%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[jelly|Jelly]]-->: el efecto de gelatina. Los botones se aplastan un poquito al pulsarlos y rebotan, la bolita de un deslizador
  se estira... Fue **diseñado por Angelo Mario Pavia** ([@Agnell02010](https://github.com/Agnell02010)) para el tema GTK de Pulsar OS y
  se portó a uikit; las constantes de "muelle" de los controles son suyas.
* La [animación](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABanimaci%C3%B3n%C2%BB%20en%20inform%C3%A1tica%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[animation|animación]]-->: en uikit no cambias un valor de golpe, **le pides que viaje** hasta el destino y el valor se calcula
  en cada dibujo. `Animated<float>` guarda ese valor que viaja.
* Una [transición](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABtransici%C3%B3n%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[transition|transición]]--> dice cómo viaja: cuánto dura y con qué "curva" (por ejemplo, un [muelle](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABmuelle%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[spring|muelle]]--> que se pasa un poco y vuelve).
* [Reducir movimiento](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABreducir%20movimiento%C2%BB%20en%20el%20escritorio%20de%20Linux%20y%20en%20las%20aplicaciones%20gr%C3%A1ficas%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20sin%20jerga. "Explícamelo con la IA de Google (AI Mode)")<!--[[reduce-motion|Reducir movimiento]]-->: una opción de accesibilidad del escritorio para personas a las que el movimiento marea o
  distrae. Si está activa, uikit apaga jelly y los rebotes **siempre**, aunque tú lo pidas.
* Un [modificador](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABmodificador%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[modifier|modificador]]--> (`.jelly(false)`, `.padding(...)`) es un método que ajusta un widget y devuelve el mismo widget, por eso
  se pueden encadenar.

## 3. El código completo

El archivo está en [`docs/tutorials/code/08-theme.cpp`](../../tutorials/code/08-theme.cpp).

<!-- example: docs/tutorials/code/08-theme.cpp -->
```cpp
#include <uikit/uikit.hpp>
using namespace uikit;

// Un widget propio con una animación: un círculo que crece y cambia de color cuando el puntero pasa por encima.
class PulseView : public Widget {
public:
    Size measureContent(Size) override { return {110, 80}; }  // tamaño que pide
    [[nodiscard]] bool isInteractive() const override { return true; }

    // Se llama cuando el puntero entra o sale. No cambiamos el valor de golpe: pedimos ir hacia él animando.
    void onHoverChanged(bool hovered) override {
        m_radius.animateTo(hovered ? 32.0f : 18.0f, now(), Transition::spring());
        m_color.animateTo(hovered ? theme().colors.green : theme().colors.accent, now(), Transition::standard());
        requestAnimationFrame();
    }

    // sample() da el valor de este instante y pide más fotogramas mientras la animación dure.
    void draw(Painter& p) override { p.fillCircle(contentRect().center(), sample(m_radius), sample(m_color)); }

private:
    Animated<float> m_radius{18.0f};
    Animated<Color> m_color{theme().colors.accent};
};

int main() {
    App app("tutorial-theme", "es.example.TutorialTheme");
    auto& window = app.createWindow({.title = "Theme and jelly", .width = 560, .height = 520});

    // 1) Claro, oscuro o el del sistema. El 0, 1, 2 del control son el orden de la lista.
    auto appearance = SegmentedControl({"Light", "Dark", "System"}, 2).onChange([&app](int i) {
        app.setAppearanceMode(i == 0 ? AppearanceMode::Light : i == 1 ? AppearanceMode::Dark : AppearanceMode::System);
    });

    // 2) Un botón por cada color de acento de la paleta. accentChoices() trae nombre y color.
    std::vector<Element> accents;
    for (const AccentChoice& choice : accentChoices())
        accents.push_back(Button(choice.name).controlSize(ControlSize::Small).onClick([&app, c = choice.color] {
            app.setAccentColor(c);
        }));

    // 3) Jelly. El botón de prueba cambia según el interruptor y el deslizador (solo para este botón).
    auto wobble = Button("Squish me").style(ButtonStyle::Prominent).jelly();
    auto jellyOn = Toggle("Jelly on this button", true).onChange([wobble](bool on) {
        wobble.node()->setJelly(on);
    });
    auto intensity = Slider(1.0f, 0.0f, 1.5f).width(180).onChange([wobble](float v) {
        wobble.node()->setJellyIntensity(v);
    });

    // 4) ¿Pide el escritorio menos movimiento? Si sí, jelly y rebotes se apagan solos.
    auto motion = Label(reducedMotion() ? "Reduce motion is ON: everything stays still"
                                        : "Reduce motion is off: animations are welcome")
                      .secondary();

    window.setContent(VStack({Label("Appearance").font(TextStyle::Headline), appearance,
                              Label("Accent colour").font(TextStyle::Headline), HStack(accents).spacing(6),
                              Label("Jelly").font(TextStyle::Headline),
                              HStack({wobble, jellyOn}).spacing(16),
                              HStack({Label("Strength"), intensity}).spacing(10),
                              Label("Animation").font(TextStyle::Headline),
                              HStack({Custom<PulseView>(), Label("Move the pointer over the circle")}).spacing(12),
                              motion})
                          .spacing(10)
                          .padding(24));
    return app.run();
}
```

## 4. Qué hace, paso a paso

1. **`PulseView`.** Un widget propio (como `VideoView` del tutorial 6) con dos valores animados: el radio y el color del círculo.
   Cuando el puntero entra (`onHoverChanged`) **pedimos** ir a un radio de 32 y al color verde, con una transición de muelle (radio) y
   una estándar (color). Al salir, volvemos. `draw()` dibuja con el valor de **ese instante** (`sample`).
2. **Apariencia.** El control segmentado llama a `app.setAppearanceMode(...)` con `Light`, `Dark` o `System`. Todos los widgets
   cambian de color al momento. Se guarda, así que la próxima vez arranca igual.
3. **Acentos.** Un bucle recorre `accentChoices()` y crea un botón por color. Cada callback captura el color con `c = choice.color` (una
   *captura con inicializador*: la lambda lleva **su propia copia** del color) y llama a `app.setAccentColor(c)`.
4. **Jelly.** El botón "Squish me" lleva `.jelly()`, que lo activa aunque el ajuste general esté apagado. El interruptor llama a
   `setJelly(on)` y el deslizador a `setJellyIntensity(v)` (0 = plano, 1 = como se diseñó, hasta 1,5 = extra gelatina). Son ajustes de **ese botón**;
   no tocamos la configuración global del escritorio.
5. **Reducir movimiento.** `reducedMotion()` dice si el escritorio lo pide, y la etiqueta lo cuenta. Si es que sí, el botón no se deforma por mucho que muevas el deslizador.
6. **Dibujar y esperar.** Cuando nada se mueve, la ventana no dibuja: no gasta batería. Solo hay fotogramas mientras dura una animación.

## 5. Compilar y ejecutar

```sh
cmake -S . -B build -G Ninja
cmake --build build
./build/mi-tema
```

```cmake
cmake_minimum_required(VERSION 3.21)
project(mi-tema CXX)

find_package(uikit REQUIRED)
add_executable(mi-tema main.cpp)
target_link_libraries(mi-tema PRIVATE uikit::uikit)
```

> Cuidado: `Light`/`Dark` se **guardan** para esta app. Para volver al comportamiento normal pulsa "System".

## 6. Qué verás

Las dos capturas de arriba (con `UIKIT_APPEARANCE=dark` y `light`, el interruptor de ejecución que uikit ofrece para pruebas;
ver [variables de entorno](../../environment.md)). Con el ratón: pulsa "Squish me" y se aplasta y rebota; mueve el
deslizador hacia 0 y deja de deformarse; pasa por el círculo y crece. Las capturas son imágenes fijas, así que el movimiento tienes que
probarlo tú.

## 7. Prueba a cambiar...

1. **Rebote grande.** En `PulseView`, cambia `Transition::spring()` por `Transition::bouncy()`.
2. **Otro color.** Cambia `theme().colors.green` por `theme().colors.red`. Hay también `orange`, `teal`, `purple`...
3. **Seguir al sistema.** Añade `auto follow = Button("Follow the desktop accent").onClick([&app] { app.setAccentFollowsSystem(true); });`
   y ponlo en la `VStack` (por ejemplo debajo de los acentos).
4. **Un botón siempre plano.** Añade `Button("Always flat").jelly(false)` junto a `wobble`. Compáralos.
5. **Probar reducir movimiento.** Ejecuta con `UIKIT_REDUCE_MOTION=1 ./build/mi-tema`: no hay deformación ni rebotes.

(Compilamos las cuatro primeras variantes.)

## 8. Si algo falla

* **"El jelly no hace nada."** Tres causas posibles: reducir movimiento está activo (`UIKIT_REDUCE_MOTION` o la opción del escritorio),
  la intensidad está en 0, o el widget está dentro de un contenedor con `.jelly(false)`.
* **`error: expected class-name before '{' token`, `'Size' does not name a type`, `'Painter' has not been declared`** (una lluvia de errores en las
  primeras líneas): te falta `using namespace uikit;`; sin él el compilador no sabe qué es `Widget`, `Size` ni `Painter`. Lo reprodujimos quitando esa línea.
* **El círculo no se anima:** acuérdate de `requestAnimationFrame()` y de dibujar con `sample(...)`, no con el valor directo.
* **Al volver a abrir la app sale en oscuro y no lo esperabas:** se guardó. Elige "System".
* **Los colores se ven raros en una de las apariencias:** usa `theme().colors...` en vez de colores fijos (`Color::hex(...)`).

## 9. Lo que has aprendido

* Los widgets usan el tema; tú cambias apariencia y acento con una línea.
* `Animated<T>` + `Transition` = movimiento suave sin temporizadores.
* Jelly se puede ajustar por widget; reducir movimiento siempre gana.
* Dibujas solo cuando hace falta, y eso ahorra batería.

¡Has terminado la ruta de tutoriales! Siguiente paso: los [conceptos explicados](../README.md) o la
[referencia](../../README.md).

← [Tutorial 7](07-varias-ventanas.md) · [Índice](../README.md)
