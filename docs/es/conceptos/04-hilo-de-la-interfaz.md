# El hilo de la interfaz

**Qué vas a entender:** por qué una app se queda "congelada", y cómo hacer trabajo lento sin que la ventana se cuelgue.

## Qué es un hilo

Un [hilo](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABhilo%C2%BB%20en%20inform%C3%A1tica%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[thread|hilo]]--> (en inglés *thread*) es una línea de trabajo dentro de un programa. Un programa sencillo tiene una sola: hace una cosa, luego otra, luego otra. Imagina un restaurante con **un solo camarero** que además cocina: si se pone a hacer un guiso de 10 minutos, nadie más recibe atención.

Con varios hilos es como tener varios empleados: uno atiende las mesas mientras otro cocina.

## El hilo de la interfaz

En uikit **todo lo que tiene que ver con la pantalla lo hace un único hilo**: el que llama a `app.run()`. Es el [hilo de la interfaz](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABhilo%20de%20la%20interfaz%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[ui-thread|hilo de la interfaz]]--> (hilo de UI). Él atiende los clics, mide, dibuja... Por eso:

* Si le das trabajo lento (descargar un archivo, calcular durante 3 segundos), la ventana **se congela**: no puede dibujar ni atender clics mientras tanto.
* Los widgets **no están preparados para que dos hilos los toquen a la vez**. Si lo haces, puede salir un texto roto, un cierre inesperado... o nada, que es peor, porque falla "a veces". Esto se llama [condición de carrera](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20una%20condici%C3%B3n%20de%20carrera%20%28data%20race%29%20entre%20hilos%20en%20programaci%C3%B3n%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[data-race|condición de carrera]]-->.

La regla de oro:

> El trabajo lento, en otro hilo. Los widgets, solo desde el hilo de la interfaz.

## Cómo se vuelve de un hilo al de la interfaz

Un hilo de trabajo no puede cambiar un Label directamente, pero puede **dejar una nota** al hilo de la interfaz: "cuando tengas un momento, haz esto". Esa nota es `app.post(función)` ([post](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABpost%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[post|post]]-->). Es como el buzón del camarero: tú dejas el pedido y él lo atiende en cuanto puede.

* `app.post(f)`: ejecuta `f` en el hilo de la interfaz en cuanto pueda. **Es la única llamada de uikit que se puede hacer desde otro hilo.**
* `app.after(segundos, f)`: ejecuta `f` en el hilo de la interfaz dentro de un rato (útil como temporizador).

## El código

<!-- example: docs/tutorials/code/c04-thread.cpp -->
```cpp
#include <uikit/uikit.hpp>
#include <chrono>
#include <string>
#include <thread>
using namespace uikit;

int main() {
    App app("concept-thread", "es.example.ConceptThread");
    auto& window = app.createWindow({.title = "The UI thread", .width = 440, .height = 170});

    auto status = Label("Working in the background...").font(TextStyle::Title3);
    auto detail = Label("The window stays responsive meanwhile.").secondary();
    auto spinner = ProgressSpinner().frame(24, 24);
    window.setContent(VStack({HStack({spinner, status}).spacing(10), detail}).spacing(12).padding(24));

    // Un HILO NUEVO hace el trabajo lento. Aquí solo simulamos que tarda (dormir 0,4 s).
    std::thread worker([&app, status, detail] {
        std::this_thread::sleep_for(std::chrono::milliseconds(400));
        int result = 6 * 7;  // el "resultado" del trabajo
        // ¡No tocamos el Label desde aquí! Pedimos al hilo de la interfaz que lo haga: post().
        app.post([status, detail, result] {
            status.node()->setText("Done: the answer is " + std::to_string(result));
            detail.node()->setText("This line was written by the UI thread.");
        });
    });

    // after() programa algo para dentro de un rato, también en el hilo de la interfaz.
    app.after(0.1, [detail] { detail.node()->setText("(app.after ran 0.1 s later, on the UI thread)"); });

    int code = app.run();
    worker.join();  // esperamos al hilo antes de salir
    return code;
}
```

![La ventana mientras el hilo trabaja: un spinner y el texto "Working in the background..."](../../images/tutorials/c04-thread.png)

Qué pasa:

1. El hilo principal construye la ventana y arranca `worker` (el hilo nuevo). Sigue su camino sin esperar.
2. `worker` duerme 0,4 s (hace como que trabaja). Mientras, la ventana funciona normal: el spinner gira y puedes mover la ventana.
3. Al acabar, `worker` no toca el `Label`: llama a `app.post(...)`. La función de dentro se ejecuta en el hilo de la interfaz y entonces sí cambia los textos. Pasados 0,4 s verás "Done: the answer is 42".
4. Al terminar `app.run()`, `worker.join()` espera a que el hilo acabe antes de salir (si no, el programa se queja).

Fíjate en la [captura](https://www.google.com/search?udm=50&q=Quiero%20aprender%20C%2B%2B%20desde%20cero%3A%20expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABcaptura%C2%BB%2C%20para%20qu%C3%A9%20sirve%20y%20mu%C3%A9strame%20un%20ejemplo%20m%C3%ADnimo%20comentado%20l%C3%ADnea%20a%20l%C3%ADnea. "Explícamelo con la IA de Google (AI Mode)")<!--[[capture|captura]]--> `[status, detail, result]`: copias de los handles y del resultado, no referencias a variables locales que podrían desaparecer.

## Errores típicos

* **Llamar a `setText` desde el hilo de trabajo.** Funciona "a veces". Usa siempre `post`.
* **Bloquear el hilo de la interfaz con `sleep`.** Si en un `onClick` haces `std::this_thread::sleep_for(3s)`, la ventana se congela 3 segundos.
* **Capturar por referencia una variable local de una función que ya terminó**: el hilo la usa cuando ya no existe. Captura por copia.

## Referencia

[Concepts: threads](../../concepts.md#threads) (inglés).

## Prueba a cambiar

Pon `milliseconds(3000)` en lugar de 400: la ventana sigue viva durante 3 s (arrastra la ventana, pulsa su botón de cerrar...) y el texto cambia al final. Probado: compila y arranca. Mira también qué pasaría poniendo ese `sleep_for` dentro de un `onClick` en lugar de en un hilo: ¡la ventana se queda helada!

---
[Anterior: estado y eventos](03-estado-y-eventos.md) · [Índice](../README.md) · Siguiente: [Animación](05-animacion.md)
