# Jelly: controles de gelatina

**Qué vas a entender:** qué es el efecto "jelly", cómo se apaga y por qué siempre respeta a quien prefiere menos movimiento.

## Qué es

El [jelly](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABjelly%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[jelly|jelly]]--> es la respuesta elástica, como de gelatina, de los controles: un botón se aplasta un poquito bajo el puntero y vuelve vibrando al soltarlo; la bolita de un interruptor se hincha y se estira mientras la arrastras; los botones rojo-amarillo-verde de la ventana se estiran hacia el puntero y rebotan. Es un detalle de "tacto": hace que la interfaz se sienta física.

> Crédito: el efecto fue **diseñado por Angelo Mario Pavia** ([@Agnell02010](https://github.com/Agnell02010)) para el tema GTK de Pulsar OS (`pulsaros-gtk-jelly`, un GTK 4 parcheado con física de muelles) y se portó a uikit desde su versión del toolkit. Las constantes de los muelles de los widgets son suyas.

Debajo hay física de muelles (mira [Animación](05-animacion.md)), pero tú no tienes que escribirla: **los controles de uikit ya vienen con jelly**.

## No gasta nada en reposo

El jelly no usa temporizadores. Un widget pide fotogramas solo mientras su muelle se mueve y deja de pedirlos cuando se calma. Una ventana quieta no gasta nada, con jelly o sin él.

## Cómo se enciende y se apaga

Tres capas, de más fuerte a más débil:

1. **"Reducir movimiento" gana siempre.** Si el escritorio pide menos animación ([reducir movimiento](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABreducir%20movimiento%C2%BB%20en%20el%20escritorio%20de%20Linux%20y%20en%20las%20aplicaciones%20gr%C3%A1ficas%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20sin%20jerga. "Explícamelo con la IA de Google (AI Mode)")<!--[[reduce-motion|reducir movimiento]]-->, una opción de accesibilidad para personas a las que el movimiento marea o distrae), nada se deforma ni rebota. Ni siquiera `.jelly(true)` lo saltaría. Para probarlo: `UIKIT_REDUCE_MOTION=1`.
2. **Por widget** (lo heredan sus hijos):
   * `Button("Guardar").jelly(false)`: este se queda plano.
   * `Button("Gelatina").jelly().jellyIntensity(1.5f)`: más gelatinoso (0 = plano, 1 = como se diseñó, hasta 1,5).
   * `HStack({...}).jelly(false)`: todo lo de dentro, plano.
3. **Ajuste global** del usuario (`UIKIT_JELLY=on|off`, o el archivo `~/.config/pulsar/uikit.conf`). Si no dices nada, manda este.

Las animaciones normales (hover, foco) siguen funcionando con el jelly apagado: lo que se quita es solo la deformación.

## El código

<!-- example: docs/tutorials/code/c07-jelly.cpp -->
```cpp
#include <uikit/uikit.hpp>
using namespace uikit;

int main() {
    App app("concept-jelly", "es.example.ConceptJelly");
    auto& window = app.createWindow({.title = "Jelly", .width = 560, .height = 200});

    // ¿Está la gelatina activa ahora? Depende del ajuste global y de "reducir movimiento" del escritorio.
    auto state = Label(reducedMotion() ? "Reduce motion is on: controls stay flat"
                                       : jellyActive() ? "Jelly is on" : "Jelly is off")
                     .secondary();

    window.setContent(
        VStack({HStack({Button("Follows the setting"),
                        Button("Always flat").jelly(false),  // este nunca se deforma
                        Button("Extra gelatin").jelly().jellyIntensity(1.5f),  // este, el máximo
                        Toggle("Switch", true)})
                    .spacing(12),
                // el ajuste de un contenedor lo heredan sus hijos
                HStack({Slider(0.4f).width(200), Checkbox("Flat group", true)}).spacing(12).jelly(false),
                state})
            .spacing(20)
            .padding(24));
    return app.run();
}
```

![Botones normales, uno siempre plano y otro con gelatina extra, un interruptor, un deslizador y la línea "Jelly is on"](../../images/tutorials/c07-jelly.png)

Pasa el ratón y pulsa cada botón: el primero sigue el ajuste, el segundo no se deforma nunca, el tercero se aplasta más. El grupo de abajo (deslizador y casilla) es plano porque su contenedor tiene `.jelly(false)`.
La última línea dice en qué estado está el jelly **ahora** (`jellyActive()`), y si "reducir movimiento" está activo (`reducedMotion()`).

Prueba a arrancarlo con `UIKIT_REDUCE_MOTION=1 ./tutorial-c07-jelly`: la etiqueta dice *"Reduce motion is on: controls stay flat"* y ningún control se deforma (comprobado en una sesión aislada).

## Referencia

[Jelly (referencia técnica)](../../jelly.md), con las constantes y cómo escribir un widget con jelly propio.

## Prueba a cambiar

* `jellyIntensity(1.5f)` → `jellyIntensity(0.5f)`: gelatina suave. (Probado.)
* Arranca con `UIKIT_JELLY=off` y compara.

---
[Anterior: temas](06-temas.md) · [Índice](../README.md) · Siguiente: [Liquid Glass](08-liquid-glass.md)
