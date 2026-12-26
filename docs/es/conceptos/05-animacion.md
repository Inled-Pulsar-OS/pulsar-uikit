# Animación

**Qué vas a entender:** cómo hace uikit que las cosas se muevan con suavidad en vez de saltar de golpe.

## Un valor que viaja

Cuando algo "salta" de un sitio a otro, parece brusco. Una [animación](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABanimaci%C3%B3n%C2%BB%20en%20inform%C3%A1tica%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[animation|animación]]--> reparte ese salto en muchos pasos pequeños durante un tiempo: como los dibujos de un flipbook (un cuadernillo que pasas rápido).

En uikit eso lo hace un `Animated<float>` ([Animated](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABAnimated%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[animated|Animated]]-->): un número que, en vez de cambiar de golpe, **viaja** desde donde está hasta donde le digas. Tiene solo tres operaciones que importan:

| Qué haces | En código | Significa |
|---|---|---|
| Dar la orden | `valor.animateTo(destino, now(), transición)` | "ve hacia allí con esta transición" (no se mueve nada todavía) |
| Preguntar dónde está | `sample(valor)` | "¿cuál es tu valor **ahora mismo**?" |
| Saltar sin animar | `valor.set(x)` | "colócate ya ahí" |

Se llama **muestreo** ([muestreo](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20significa%20muestrear%20una%20animaci%C3%B3n%20%28calcular%20su%20valor%20en%20cada%20fotograma%20seg%C3%BAn%20el%20tiempo%29%20en%20programaci%C3%B3n%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[sampling|muestreo]]-->): cada vez que se dibuja un fotograma ([frame](https://www.google.com/search?udm=50&q=Soy%20nuevo%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABfotograma%C2%BB%3F%20Expl%C3%ADcalo%20con%20palabras%20sencillas%2C%20una%20analog%C3%ADa%20y%20un%20ejemplo%20corto. "Explícamelo con la IA de Google (AI Mode)")<!--[[frame|frame]]-->, una "foto" de la ventana; ~60 por segundo) se pregunta el valor del momento. Por eso las animaciones son suaves y no necesitan temporizadores tuyos.

## Transición y curva

La [Transition](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABtransici%C3%B3n%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[transition|Transition]]--> dice cuánto dura (`duration`, en segundos) y con qué **curva** va ([curva de aceleración](https://www.google.com/search?udm=50&q=Soy%20nuevo%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABcurva%20de%20suavizado%C2%BB%3F%20Expl%C3%ADcalo%20con%20palabras%20sencillas%2C%20una%20analog%C3%ADa%20y%20un%20ejemplo%20corto. "Explícamelo con la IA de Google (AI Mode)")<!--[[easing-curve|curva de aceleración]]-->). Es la diferencia entre un coche que va siempre a 50 km/h y otro que arranca despacio y frena suave:

* `Linear`: velocidad constante, algo robótico.
* `EaseOut`: sale rápido y **frena** al llegar. Es lo habitual.
* `Spring` ([muelle](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABmuelle%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[spring|muelle]]-->): llega y se pasa un poquito antes de asentarse, como un muelle.
* `Bouncy`: lo mismo con más rebote (para ventanas emergentes).

Atajos: `Transition::fast()` (0,15 s), `standard()` (0,25 s), `spring()`, `bouncy()`.

## Pedir más fotogramas

uikit no dibuja de continuo (gastaría batería): dibuja solo cuando algo cambia. Una animación en marcha le dice "necesito otro fotograma" con `requestAnimationFrame()`. `sample()` ya lo hace por ti mientras el valor se mueve; cuando llega, deja de pedirlos y la ventana vuelve a no gastar nada.

## El código

Tres puntos hacen el mismo recorrido con tres curvas distintas.

<!-- example: docs/tutorials/code/c05-animation.cpp -->
```cpp
#include <uikit/uikit.hpp>
using namespace uikit;

// Un widget propio con tres puntos que viajan de izquierda a derecha, cada uno con una curva distinta.
class RaceView : public Widget {
public:
    Size measureContent(Size) override { return {400, 120}; }

    // Se llama desde el botón. animateTo NO mueve nada ya: solo dice "ve hacia allí con esta transición".
    void go() {
        m_right = !m_right;
        float target = m_right ? 1.0f : 0.0f;
        m_linear.animateTo(target, now(), Transition{1.0f, Curve::Linear});
        m_ease.animateTo(target, now(), Transition{1.0f, Curve::EaseOut});
        m_spring.animateTo(target, now(), Transition::bouncy(1.0f));
        requestAnimationFrame();  // "necesito dibujar otro fotograma"
    }

    void draw(Painter& p) override {
        Rect r = contentRect();
        const Animated<float>* rows[] = {&m_linear, &m_ease, &m_spring};
        for (int i = 0; i < 3; ++i) {
            float y = r.y + 20 + 40.0f * i;
            p.fillRoundedRect({r.x, y - 2, r.width, 4}, 2, theme().colors.fill);
            // sample() = "¿dónde está el punto AHORA?" y pide más fotogramas mientras se mueva.
            float t = sample(*rows[i]);
            p.fillCircle({r.x + 10 + t * (r.width - 20), y}, 10, theme().colors.accent);
        }
    }

private:
    bool m_right = false;
    Animated<float> m_linear{0.0f}, m_ease{0.0f}, m_spring{0.0f};
};

int main() {
    App app("concept-animation", "es.example.ConceptAnimation");
    auto& window = app.createWindow({.title = "Animation", .width = 460, .height = 280});
    auto race = Custom<RaceView>();
    window.setContent(VStack({Label("Linear / ease-out / bouncy"), race,
                              Button("Go!").style(ButtonStyle::Prominent).onClick([race] { race.node()->go(); })})
                          .spacing(12)
                          .padding(24));
    return app.run();
}
```

![Tres pistas con un punto azul a la izquierda de cada una y un botón Go!](../../images/tutorials/c05-animation.png)

Pulsa **Go!**: el punto de arriba (lineal) va a velocidad constante, el del medio frena al final, y el de abajo se pasa un poco del final y vuelve (rebote). Pulsa otra vez y vuelven.

Este ejemplo crea un widget propio (`RaceView`). Si aún no te sientes cómodo con las clases, no pasa nada: fíjate solo en `go()` (la orden) y `draw()` (la pregunta con `sample`). Más sobre widgets propios en [Custom drawing](../../drawing.md).

Los controles de uikit (botones, interruptores) **ya se animan solos**: hover, pulsación, foco. Solo animas tú cuando haces un widget propio. Y antes de añadir movimiento decorativo, comprueba `reducedMotion()` (mira [Jelly](07-jelly.md)): hay personas a las que el movimiento les molesta.

## Referencia

[Animation](../../animation.md) (inglés).

## Prueba a cambiar

* Pon `Transition{3.0f, Curve::Linear}` en la primera línea de `go()`: el punto lineal tarda 3 s, y ves las diferencias de velocidad entre los tres.
* Cambia `Transition::bouncy(1.0f)` por `Transition::spring(1.0f)`: menos rebote.

(Probados: compilan y arrancan.)

---
[Anterior: el hilo de la interfaz](04-hilo-de-la-interfaz.md) · [Índice](../README.md) · Siguiente: [Temas](06-temas.md)
