# Tutorial 7: Varias ventanas y diálogos

**Qué conseguirás:** una app con una ventana principal que abre más ventanas, un diálogo de confirmación y la pregunta
clásica "¿Seguro que quieres cerrar sin guardar?".

![Una ventana de diálogo con la pregunta Discard your changes? y los botones Cancel y Discard](../../images/tutorials/07-windows-dialog.png)

## 1. Objetivo

Una pequeña app de notas. Escribes en un campo, el título avisa de que hay cambios sin guardar, y si intentas cerrar
la ventana te sale un diálogo para confirmar. Además un botón abre ventanas extra.

## 2. Conceptos nuevos

* Una [ventana](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABventana%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[window|ventana]]--> es un rectángulo del escritorio que pertenece a tu app: tiene barra de título, tamaño y contenido. Una app puede
  tener muchas. `app.createWindow(...)` crea una y te devuelve una **referencia** ([referencia](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABreferencia%C2%BB%20en%20programaci%C3%B3n%20con%20C%2B%2B%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[reference|referencia]]-->, `Window&`: un segundo
  nombre para la misma ventana, no una copia).
* Una [ventana de diálogo](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABdi%C3%A1logo%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[dialog|ventana de diálogo]]--> es una ventana pequeña para preguntar o avisar de algo. En uikit es una ventana normal con
  `.dialog = true`: sin barra de título, con esquinas redondeadas, y **tú pones los botones**.
* Un [evento](https://www.google.com/search?udm=50&q=Soy%20nuevo%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABevento%C2%BB%3F%20Expl%C3%ADcalo%20con%20palabras%20sencillas%2C%20una%20analog%C3%ADa%20y%20un%20ejemplo%20corto. "Explícamelo con la IA de Google (AI Mode)")<!--[[event|evento]]--> de ventana: "el usuario intentó cerrarla" (`onCloseRequested`) y "ya se cerró" (`onClosed`).
* Un [callback](https://www.google.com/search?udm=50&q=Soy%20nuevo%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABcallback%C2%BB%3F%20Expl%C3%ADcalo%20con%20palabras%20sencillas%2C%20una%20analog%C3%ADa%20y%20un%20ejemplo%20corto. "Explícamelo con la IA de Google (AI Mode)")<!--[[callback|callback]]--> y una [lambda](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABlambda%C2%BB%20en%20C%2B%2B%3F%20Expl%C3%ADcalo%20paso%20a%20paso%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20un%20ejemplo%20corto%20de%20c%C3%B3digo. "Explícamelo con la IA de Google (AI Mode)")<!--[[lambda|lambda]]-->, otra vez: son la forma de decir "cuando pase X, haz Y".
* [El bucle de eventos](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABbucle%20de%20eventos%C2%BB%20en%20inform%C3%A1tica%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[event-loop|El bucle de eventos]]--> (`app.run()`): el programa se queda dando vueltas esperando cosas (clics, teclas...). Termina cuando se
  cierra la **última** ventana o cuando llamas a `app.quit()`.
* [Estado](https://www.google.com/search?udm=50&q=Soy%20nuevo%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABestado%C2%BB%3F%20Expl%C3%ADcalo%20con%20palabras%20sencillas%2C%20una%20analog%C3%ADa%20y%20un%20ejemplo%20corto. "Explícamelo con la IA de Google (AI Mode)")<!--[[state|Estado]]-->: `unsaved` (¿hay cambios sin guardar?) es una variable que recuerda algo, como en el tutorial 2.
* Una [caja de texto (TextField)](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABTextField%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[text-field|caja de texto (TextField)]]--> es donde escribe el usuario.

## 3. El código completo

El archivo está en [`docs/tutorials/code/07-windows.cpp`](../../tutorials/code/07-windows.cpp).

<!-- example: docs/tutorials/code/07-windows.cpp -->
```cpp
#include <uikit/uikit.hpp>
using namespace uikit;

int main() {
    App app("tutorial-windows", "es.example.TutorialWindows");

    // La ventana principal. autosaveName = "main" hace que la app recuerde su tamaño entre ejecuciones.
    auto& mainWindow = app.createWindow({.title = "Notes", .width = 460, .height = 260, .autosaveName = "main"});

    bool unsaved = false;  // ¿hay cambios sin guardar?
    int opened = 0;  // cuántas ventanas extra hemos abierto

    // Una ventana de diálogo: sin barra de título, tú pones los botones. Le pasamos el mensaje y qué hacer al aceptar.
    auto askDialog = [&app](std::string question, std::function<void()> onYes) {
        auto& d = app.createWindow({.title = "Question", .width = 320, .height = 120, .resizable = false, .dialog = true});
        d.setContent(VStack({Label(question).font(TextStyle::Headline).verbatim(),
                             HStack({Spacer(), Button("Cancel").onClick([&d] { d.close(); }),
                                     Button("Discard").style(ButtonStyle::Destructive).onClick([&d, onYes] {
                                         onYes();  // hacemos lo que se pidió...
                                         d.close();  // ...y cerramos el diálogo (siempre al final, la ventana se destruye)
                                     })})
                                 .spacing(8)})
                         .spacing(16)
                         .padding(20));
    };

    // El texto de la nota. Cada vez que cambia, marcamos "sin guardar" y lo avisamos en el título.
    auto note = TextField("Write something, then try to close the window").onChange([&](const std::string&) {
        unsaved = true;
        mainWindow.setTitle("Notes - edited");
    });

    mainWindow.setContent(
        VStack({note,
                HStack({Button("New window").onClick([&] {
                            // Una ventana normal, con su barra de título. Se puede cerrar sola.
                            auto& w = app.createWindow({.title = "Extra window " + std::to_string(++opened), .width = 300, .height = 160});
                            w.setContent(VStack({Label("I am another window").font(TextStyle::Headline),
                                                 Label("Close me; the app keeps running.").secondary()})
                                             .spacing(8)
                                             .padding(24));
                        }),
                        Button("Save").onClick([&] {
                            unsaved = false;
                            mainWindow.setTitle("Notes");
                        })})
                    .spacing(8)})
            .spacing(12)
            .padding(24));

    // Se llama cuando el usuario intenta cerrar la ventana. Devolver false = "no cierres todavía".
    mainWindow.onCloseRequested([&] {
        if (!unsaved) return true;
        askDialog("Discard your changes?", [&] {
            unsaved = false;
            mainWindow.close();  // close() directamente nunca se veta
        });
        return false;
    });

    // Cuando la ventana principal se ha cerrado del todo, terminamos la app (aunque queden ventanas extra).
    mainWindow.onClosed([&app] { app.quit(); });

    return app.run();
}
```

## 4. Qué hace, paso a paso

1. **Ventana principal.** `createWindow({...})` con título, ancho y alto en puntos. `autosaveName = "main"` hace que uikit
   recuerde el tamaño que le diste y lo restaure al abrir otra vez (usa los ajustes del tutorial 5).
2. **Dos variables de estado.** `unsaved` e `opened`. Los callbacks las leen y las cambian (por eso `[&]`).
3. **`askDialog`.** Una función que **fabrica** diálogos: recibe la pregunta y qué hacer si dices que sí. Crea una ventana con
   `.dialog = true`, le pone una pregunta y dos botones. "Cancel" solo cierra el diálogo. "Discard" ejecuta lo pedido y
   luego cierra el diálogo.
4. **El orden importa.** Dentro del botón llamamos a `d.close()` **al final**: cerrar la ventana destruye sus botones y con
   ellos la lambda que se está ejecutando. Después de `close()` no se debe tocar nada de esa ventana.
5. **El campo de texto.** Cada vez que cambia (`onChange`) ponemos `unsaved = true` y cambiamos el título con `setTitle`.
6. **"New window".** Crea otra ventana normal con un mensaje. Se puede cerrar sin que pase nada en la app.
7. **"Save".** Pone `unsaved = false` y quita "edited" del título (aquí no guardamos nada de verdad; es solo el esqueleto).
8. **`onCloseRequested`.** Se llama cuando el usuario pulsa el botón rojo. Si no hay cambios devuelve `true` ("cierra"). Si
   los hay, abre el diálogo y devuelve `false` ("**todavía no**"). Si luego eliges "Discard", el diálogo llama a
   `mainWindow.close()`, que **nunca** se veta (por eso no entra en bucle).
9. **`onClosed`.** Cuando la principal se ha cerrado del todo llamamos a `app.quit()`. Sin esa línea la app seguiría viva mientras
   quedase alguna ventana extra abierta.

> **Analogía.** Una app es una casa. Cada ventana es una habitación con su luz. `app.run()` es "la casa está abierta". Se cierra
> cuando se apaga la última luz... o cuando tú dices `quit()` y echas a todos.

## 5. Compilar y ejecutar

```sh
cmake -S . -B build -G Ninja
cmake --build build
./build/mis-ventanas
```

con este `CMakeLists.txt` (como el del tutorial 5, cambiando el nombre):

```cmake
cmake_minimum_required(VERSION 3.21)
project(mis-ventanas CXX)

find_package(uikit REQUIRED)
add_executable(mis-ventanas main.cpp)
target_link_libraries(mis-ventanas PRIVATE uikit::uikit)
```

## 6. Qué verás

Al arrancar, solo la ventana principal (en una captura automática se guarda la primera ventana):

![La ventana principal Notes con un campo de texto y los botones New window y Save](../../images/tutorials/07-windows.png)

Escribe algo: el título pasa a "Notes - edited". Pulsa el botón rojo: aparece el diálogo de la imagen de arriba. "Cancel"
te devuelve a la nota; "Discard" cierra la ventana y termina la app. Pulsa "Save" antes y se cierra sin preguntar.

## 7. Prueba a cambiar...

1. **Diálogo con barra de título.** En `askDialog` cambia `.resizable = false, .dialog = true` por `.resizable = true, .dialog = false`.
   Es una ventana normal: compara cómo se ve.
2. **Ver el diálogo al arrancar.** Antes de `return app.run();` escribe `askDialog("Hello again?", [] {});`.
3. **Sin `onClosed`.** Borra la línea del `app.quit()`. Abre una ventana extra y cierra la principal: la app sigue viva hasta
   que cierres todas. Así funcionan las apps "normales".
4. **Ventana de tamaño fijo.** En la ventana extra añade `.resizable = false` dentro de las llaves de `createWindow`.
5. **Otro texto.** Cambia "Discard" por "Throw away".

(Compilamos las cuatro primeras variantes de verdad.)

## 8. Si algo falla

* **Tu programa se cierra de golpe al pulsar "Discard".** Revisa que `d.close()` sea lo **último** que hace el botón.
* **No sale el diálogo y la ventana se cierra:** `onCloseRequested` devuelve `true` siempre. Comprueba que pones `unsaved = true`.
* **"La app no termina al cerrar la principal":** falta `onClosed(... quit ...)` y hay ventanas extra abiertas.
* **Error `use of deleted function 'uikit::Window::Window(const uikit::Window&)'`** ("uso de una función eliminada"): escribiste
  `auto mainWindow = ...` en vez de `auto& mainWindow = ...`. Sin el `&` intentas **copiar** la ventana, y una `Window` no se
  puede copiar. Lo reprodujimos así. Usa siempre `auto&`.
* **Una captura solo muestra la primera ventana.** Es lo normal. Para fotografiar otra, `UIKIT_SCREENSHOT_WINDOW=last` (ver
  [variables de entorno](../../environment.md)).

## 9. Lo que has aprendido

* Cada ventana se crea con `createWindow`; un diálogo es una ventana con `.dialog = true`.
* `onCloseRequested` puede decir "todavía no"; `close()` directo no se veta.
* `app.run()` acaba al cerrarse la última ventana, o con `quit()`.
* Un callback puede crear ventanas nuevas: la interfaz **reacciona** a lo que pasa.

← [Tutorial 6](06-reproductor.md) · [Índice](../README.md) · [Tutorial 8: tema, jelly y animación](08-tema-y-jelly.md) →
