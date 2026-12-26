# Estado y eventos

**Qué vas a entender:** cómo una app "se entera" de lo que hace el usuario y cómo cambia lo que se ve.

## Estado: lo que la app recuerda

El [estado](https://www.google.com/search?udm=50&q=Soy%20nuevo%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABestado%C2%BB%3F%20Expl%C3%ADcalo%20con%20palabras%20sencillas%2C%20una%20analog%C3%ADa%20y%20un%20ejemplo%20corto. "Explícamelo con la IA de Google (AI Mode)")<!--[[state|estado]]--> es la memoria de tu app: cuántas veces se pulsó, qué texto hay escrito, si un interruptor está activo. En uikit **el estado es simplemente una [variable](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABvariable%C2%BB%20en%20C%2B%2B%3F%20Expl%C3%ADcalo%20paso%20a%20paso%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20un%20ejemplo%20corto%20de%20c%C3%B3digo. "Explícamelo con la IA de Google (AI Mode)")<!--[[variable|variable]]--> normal de C++**: `int count = 0;`. No hay magia. Los widgets solo *muestran* el estado; si la variable cambia, te toca a ti decirle al widget que se actualice (con `setText`, `setValue`...).

## Evento: algo que ocurre

Un [evento](https://www.google.com/search?udm=50&q=Soy%20nuevo%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABevento%C2%BB%3F%20Expl%C3%ADcalo%20con%20palabras%20sencillas%2C%20una%20analog%C3%ADa%20y%20un%20ejemplo%20corto. "Explícamelo con la IA de Google (AI Mode)")<!--[[event|evento]]--> es "algo ha pasado": el usuario pulsó un botón, movió el ratón, escribió una letra, tocó una tecla. La app no sabe cuándo ocurrirá, así que hace algo parecido a un portero de hotel: se queda esperando y, cuando llega alguien, atiende.

Ese "quedarse esperando" es el [bucle de eventos](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABbucle%20de%20eventos%C2%BB%20en%20inform%C3%A1tica%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[event-loop|bucle de eventos]]-->: el `app.run()` del final de tu `main`. Hace esto una y otra vez hasta que se cierra la última ventana:

```
        ┌──────────────────────────────┐
        ▼                              │
  esperar un evento ──► ¿a quién le toca? ──► ejecutar su respuesta
  (clic, tecla, ratón)    (botón, campo...)     (tu callback)
```

## Callback: "llámame cuando pase"

¿Cómo le dices al botón qué hacer cuando lo pulsen? Le dejas una función para que la llame ella: eso es un [callback](https://www.google.com/search?udm=50&q=Soy%20nuevo%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABcallback%C2%BB%3F%20Expl%C3%ADcalo%20con%20palabras%20sencillas%2C%20una%20analog%C3%ADa%20y%20un%20ejemplo%20corto. "Explícamelo con la IA de Google (AI Mode)")<!--[[callback|callback]]-->. Es como dejarle tu número de teléfono a alguien: "llámame cuando llegue el paquete".

En C++ esa función suele ser una [lambda](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABlambda%C2%BB%20en%20C%2B%2B%3F%20Expl%C3%ADcalo%20paso%20a%20paso%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20un%20ejemplo%20corto%20de%20c%C3%B3digo. "Explícamelo con la IA de Google (AI Mode)")<!--[[lambda|lambda]]-->: una función pequeña sin nombre escrita en el sitio, con esta pinta: `[captura](parámetros) { cuerpo }`. Los corchetes del principio dicen qué variables de fuera puede usar la función: es la [captura](https://www.google.com/search?udm=50&q=Quiero%20aprender%20C%2B%2B%20desde%20cero%3A%20expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABcaptura%C2%BB%2C%20para%20qu%C3%A9%20sirve%20y%20mu%C3%A9strame%20un%20ejemplo%20m%C3%ADnimo%20comentado%20l%C3%ADnea%20a%20l%C3%ADnea. "Explícamelo con la IA de Google (AI Mode)")<!--[[capture|captura]]-->. `[&count]` = "usa la variable `count` original" y `[title]` = "usa una copia de este handle" (barata, recuerda: es un mando a distancia).

## El código

<!-- example: docs/tutorials/code/c03-events.cpp -->
```cpp
#include <uikit/uikit.hpp>
#include <string>
using namespace uikit;

int main() {
    App app("concept-events", "es.example.ConceptEvents");
    auto& window = app.createWindow({.title = "State and events", .width = 460, .height = 300});

    // ESTADO: una variable normal. Los widgets solo la muestran.
    int count = 0;
    auto shown = Label("Count: 0").font(TextStyle::Title2).verbatim();
    auto log = Label("Nothing has happened yet").secondary().verbatim();

    // Esta función (la "receta") pone el estado en pantalla. La llamaremos desde varios eventos.
    auto refresh = [&count, shown] { shown.node()->setText("Count: " + std::to_string(count)); };

    // EVENTO 1: clic en el botón. El callback se ejecuta cada vez que ocurre.
    auto plus = Button("+1").style(ButtonStyle::Prominent).onClick([&count, refresh, log] {
        ++count;
        refresh();
        log.node()->setText("You clicked the button");
    });

    // EVENTO 2: escribir en un campo de texto.
    auto field = TextField("Type here").onChange([log](const std::string& text) {
        log.node()->setText("You typed: " + text);
    });

    // EVENTO 3: una combinación de teclas para toda la ventana (Ctrl+K). Devolver true = "yo me encargo".
    window.onKey([&count, refresh, log](const KeyEvent& e) {
        if (e.primary() && e.key == Key::K) {
            count += 10;
            refresh();
            log.node()->setText("You pressed Ctrl+K");
            return true;
        }
        return false;
    });

    window.setContent(VStack({shown, plus, field, log, Label("Tip: press Ctrl+K").tertiary()}).spacing(12).padding(24));
    return app.run();
}
```

![La ventana del programa: un contador, un botón +1, un campo de texto y una línea de registro](../../images/tutorials/c03-events.png)

Lo que ocurre, paso a paso:

1. `count` es el estado. `refresh` es una "receta" que lo pone en pantalla.
2. Pulsas **+1**: el bucle de eventos ve el clic, busca el botón bajo el ratón y ejecuta su callback. Este suma 1, llama a `refresh()` y cambia la línea de registro.
3. Escribes en el campo de texto: cada letra dispara `onChange`, que recibe el texto [entero](https://www.google.com/search?udm=50&q=Quiero%20aprender%20C%2B%2B%20desde%20cero%3A%20expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABentero%C2%BB%2C%20para%20qu%C3%A9%20sirve%20y%20mu%C3%A9strame%20un%20ejemplo%20m%C3%ADnimo%20comentado%20l%C3%ADnea%20a%20l%C3%ADnea. "Explícamelo con la IA de Google (AI Mode)")<!--[[integer|entero]]--> hasta ese momento.
4. Pulsas **Ctrl+K**: el evento de teclado no va a ningún botón, va a la ventana (`window.onKey`). Devuelves `true` si lo has usado y `false` si no era para ti.

## Otros eventos que existen

* [Eventos de puntero](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABevento%20de%20puntero%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[pointer-event|Eventos de puntero]]-->: ratón o trackpad (pulsar, soltar, mover, rueda). Van al widget que está **bajo** el puntero.
* [Eventos de teclado](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABevento%20de%20teclado%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[keyboard-event|Eventos de teclado]]-->: van al widget que tiene el [foco](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABfoco%C2%BB%20en%20inform%C3%A1tica%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[focus|foco]]--> (el que "está seleccionado"; con la tecla Tab pasas de uno a otro). Si ninguno los usa, llegan a la ventana: así se hacen los [atajos](https://www.google.com/search?udm=50&q=Soy%20nuevo%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABatajo%20de%20teclado%C2%BB%3F%20Expl%C3%ADcalo%20con%20palabras%20sencillas%2C%20una%20analog%C3%ADa%20y%20un%20ejemplo%20corto. "Explícamelo con la IA de Google (AI Mode)")<!--[[shortcut|atajos]]-->.
* [Entrada de texto](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABentrada%20de%20texto%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[text-input|Entrada de texto]]-->: lo que escribes (con acentos, teclados virtuales, métodos de entrada...) llega al campo con foco.
* [Cursor](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABcursor%C2%BB%20en%20inform%C3%A1tica%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[cursor|Cursor]]-->: la forma del puntero (flecha, mano, I) la elige cada widget.

`e.primary()` es "la tecla de atajo principal": Ctrl en Linux.

## Referencia

[Events and input](../../events.md), [Windows and the App](../../windows.md) (inglés).

## Prueba a cambiar

* Cambia el atajo a **Ctrl+Mayús+K**: `e.primary() && e.shift() && e.key == Key::K`.
* Añade un botón "-1" que reste: `Button("-1").onClick([&count, refresh] { --count; refresh(); })` y colócalo con `HStack({plus, minus})`.

(Ambos probados: compilan y arrancan.)

---
[Anterior: layout](02-layout.md) · [Índice](../README.md) · Siguiente: [El hilo de la interfaz](04-hilo-de-la-interfaz.md)
