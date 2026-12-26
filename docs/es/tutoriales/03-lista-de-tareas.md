# Tutorial 3: Lista de tareas

**Qué conseguirás:** una app donde escribes tareas, las añades a una lista, las marcas como hechas y borras las hechas.
Aprenderás a manejar **listas de datos** y a **volver a dibujar la pantalla a partir de ellos**.

![La lista de tareas con dos tareas, una marcada](../../images/tutorials/03-todo.png)

## 1. Objetivo

Una caja de texto con un botón **Add**, una lista de casillas (una por tarea), el recuento "1 pending" y un botón **Remove done**.

## 2. Conceptos nuevos

* Un [campo de texto (TextField)](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABTextField%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[text-field|campo de texto (TextField)]]--> es un widget donde el usuario escribe. Avisa cuando cambia el texto o
  cuando pulsa Intro.
* Una [casilla (Checkbox)](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABCheckbox%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[checkbox|casilla (Checkbox)]]--> es un cuadradito que se marca y se desmarca, con un texto al lado.
* Un [ScrollView](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABScrollView%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[scroll-view|ScrollView]]--> es una "ventanilla" que muestra solo una parte de algo más grande y deja deslizarlo
  (si hay 50 tareas, no caben todas: se desplaza).
* Un [vector (std::vector)](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABstd%3A%3Avector%C2%BB%20en%20C%2B%2B%3F%20Expl%C3%ADcalo%20paso%20a%20paso%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20un%20ejemplo%20corto%20de%20c%C3%B3digo. "Explícamelo con la IA de Google (AI Mode)")<!--[[std-vector|vector (std::vector)]]--> es una lista que crece: guarda muchos elementos del mismo tipo, uno detrás de otro.
* Un [struct](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABestructura%C2%BB%20en%20programaci%C3%B3n%20con%20C%2B%2B%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[struct|struct]]--> agrupa varios datos que van juntos: aquí, el texto de la tarea y si está hecha.
* Un [bucle](https://www.google.com/search?udm=50&q=Quiero%20aprender%20C%2B%2B%20desde%20cero%3A%20expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABbucle%C2%BB%2C%20para%20qu%C3%A9%20sirve%20y%20mu%C3%A9strame%20un%20ejemplo%20m%C3%ADnimo%20comentado%20l%C3%ADnea%20a%20l%C3%ADnea. "Explícamelo con la IA de Google (AI Mode)")<!--[[loop|bucle]]--> repite un trozo de código varias veces: aquí, "para cada tarea de la lista".
* Un [shared_ptr](https://www.google.com/search?udm=50&q=Quiero%20aprender%20C%2B%2B%20desde%20cero%3A%20expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABstd%3A%3Ashared_ptr%C2%BB%2C%20para%20qu%C3%A9%20sirve%20y%20mu%C3%A9strame%20un%20ejemplo%20m%C3%ADnimo%20comentado%20l%C3%ADnea%20a%20l%C3%ADnea. "Explícamelo con la IA de Google (AI Mode)")<!--[[shared-ptr|shared_ptr]]--> es un "puntero compartido": un dato que sigue vivo mientras **alguien** lo use. Lo usamos
  para que la lista no desaparezca mientras los botones aún la necesitan.
* [if](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABcondicional%C2%BB%20en%20C%2B%2B%3F%20Expl%C3%ADcalo%20paso%20a%20paso%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20un%20ejemplo%20corto%20de%20c%C3%B3digo. "Explícamelo con la IA de Google (AI Mode)")<!--[[if-else|if]]--> es una decisión: "si pasa esto, haz aquello".

## 3. El código completo

El archivo está en [`docs/tutorials/code/03-todo.cpp`](../../tutorials/code/03-todo.cpp).

<!-- example: docs/tutorials/code/03-todo.cpp -->
```cpp
// Tutorial 3: Lista de tareas. Añadir, marcar y quitar tareas.
#include <memory>
#include <string>
#include <vector>

#include <uikit/uikit.hpp>

using namespace uikit;

// Una tarea: su texto y si está hecha. Un "struct" agrupa datos que van juntos.
struct Task {
    std::string text;
    bool done = false;
};

// Cuenta cuántas tareas faltan y escribe la frase del pie.
std::string pendingText(const std::vector<Task>& tasks) {
    int pending = 0;
    for (const Task& t : tasks)  // bucle "para cada tarea t"
        if (!t.done) ++pending;
    return std::to_string(pending) + " pending";
}

int main() {
    App app("tutorial-todo", "es.example.TutorialTodo");
    auto& window = app.createWindow({.title = "To-do", .width = 380, .height = 440});

    // El ESTADO: una lista (std::vector) de tareas. Dos de ejemplo para no empezar vacíos.
    // shared_ptr: la lista vive mientras la use algún callback (así no hay riesgos al cerrar).
    auto tasks = std::make_shared<std::vector<Task>>(std::vector<Task>{{"Learn uikit", true}, {"Build my first app", false}});

    // La columna de tareas, vacía por ahora; la rellenará la función rebuild().
    auto column = VStack({}).spacing(4);
    auto input = TextField("New task");
    auto status = Label("").secondary().verbatim();

    // rebuild borra las filas y las crea otra vez a partir de la lista. Es lo más simple: "dibuja de nuevo desde los datos".
    auto rebuild = [tasks, column, status]() mutable {
        column.clear();  // quita todas las filas viejas
        for (std::size_t i = 0; i < tasks->size(); ++i) {  // un bucle: repite para cada tarea
            // Una casilla por tarea. Al marcarla, guardamos el cambio en la lista y actualizamos el pie.
            column.add(Checkbox((*tasks)[i].text, (*tasks)[i].done).onChange([tasks, status, i](bool on) mutable {
                (*tasks)[i].done = on;
                status.setText(pendingText(*tasks));
            }));
        }
        status.setText(pendingText(*tasks));
    };

    // Añadir: coge el texto, si no está vacío lo añade, vacía la caja y redibuja.
    auto add = [tasks, input, rebuild]() mutable {
        if (input.value().empty()) return;
        tasks->push_back({input.value(), false});
        input.setText("");
        rebuild();
    };
    input.onSubmit([add](const std::string&) mutable { add(); });  // pulsar Enter también añade

    // Quitar hechas: std::erase_if borra de la lista todas las tareas que cumplan la condición.
    auto clearDone = Button("Remove done").onClick([tasks, rebuild]() mutable {
        std::erase_if(*tasks, [](const Task& t) { return t.done; });
        rebuild();
    });

    rebuild();  // primer dibujado

    window.setContent(VStack({HStack({input, Button("Add").style(ButtonStyle::Prominent).onClick(add)}).spacing(8),
                              ScrollView(column).height(250), HStack({status, Spacer(), clearDone})})
                          .spacing(12)
                          .padding(20));
    return app.run();
}
```

## 4. Qué hace, paso a paso

### Los datos van primero

La app tiene **un solo sitio donde viven los datos**: `tasks`, un `std::vector<Task>`. Cada `Task` tiene un `text` y un
`done`. La pantalla es solo un reflejo. Esta separación es la clave de las apps bien hechas: primero los datos, luego
"qué se ve" según los datos.

`std::make_shared<...>(...)` crea esa lista dentro de un `shared_ptr`. ¿Por qué? Porque los callbacks de los botones
se ejecutan **más tarde**, y quieren seguir teniendo la lista aunque la función que la creó ya no esté. Cada lambda
guarda una copia del `shared_ptr` (por eso aparece `tasks` en las capturas `[tasks, ...]`), y la lista vive hasta que muere la última copia.
Se accede con `(*tasks)[i]` o con `tasks->push_back(...)`: la flecha `->` significa "ve a lo que apunta".

### `rebuild`: dibujar de nuevo desde los datos

```cpp
column.clear();
for (std::size_t i = 0; i < tasks->size(); ++i) { ... column.add(Checkbox(...)); }
```

`column` es una `VStack` vacía. `rebuild` la vacía (`clear`) y, con un bucle<!--[[loop|bucle]]--> `for`, añade (`add`) una casilla por
cada tarea. El bucle dice: empieza con `i = 0`; mientras `i` sea menor que el número de tareas, haz lo de dentro y
luego suma 1 a `i`. Así `i` vale 0, 1, 2... una vez por tarea.

¿Es eficiente borrar y recrear? Para una lista de tareas, de sobra. Es la técnica más sencilla y la más difícil de
equivocar: tras cada cambio, la pantalla se rehace **entera** a partir de los datos, y nunca se queda desincronizada.

### Marcar una tarea

Cada `Checkbox` recibe un callback (`onChange`) que recibe un `bool` (`on`: marcada o no). Guardamos ese valor en
`(*tasks)[i].done` y actualizamos el recuento del pie con `pendingText`. Ojo: aquí **no** llamamos a `rebuild`, porque
estaríamos destruyendo la casilla justo mientras uikit está ejecutando su propio callback, y eso es un riesgo. Cuando
solo cambia un valor, basta con actualizar ese valor.

### Añadir y quitar

* `add` toma lo escrito (`input.value()`), si no está vacío (if<!--[[if-else|if]]-->) lo mete al final de la lista
  (`push_back`), vacía la caja (`setText("")`) y llama a `rebuild`. Se usa en dos sitios: el botón **Add** y
  `input.onSubmit(...)`, que se ejecuta al pulsar Intro dentro de la caja.
* **Remove done** usa `std::erase_if`, que borra de la lista todo elemento para el que la condición sea cierta. La condición es otra
  lambda: `[](const Task& t) { return t.done; }`.

### El ScrollView

`ScrollView(column).height(250)` mete la columna en una ventanilla de 250 puntos de alto. Si hay más tareas de las que
caben, aparecen scrollbars y puedes desplazarte con la rueda o el trackpad.

```
Window
└── VStack
    ├── HStack: TextField + Button Add
    ├── ScrollView
    │   └── VStack (column)
    │       ├── Checkbox "Learn uikit"
    │       └── Checkbox "Build my first app"
    └── HStack: Label "1 pending" + Spacer + Button Remove done
```

(`Spacer()` es un hueco elástico que empuja al botón hacia la derecha.)

## 5. Compilar y ejecutar

Igual que en el tutorial anterior: carpeta con `main.cpp` (este código) y este `CMakeLists.txt`:

```cmake
cmake_minimum_required(VERSION 3.21)
project(tareas CXX)
find_package(uikit REQUIRED)
add_executable(tareas main.cpp)
target_link_libraries(tareas PRIVATE uikit::uikit)
```

```sh
cmake -S . -B build -G Ninja && cmake --build build && ./build/tareas
```

Desde el repositorio: `./build/tutorials/tutorial-03-todo` (tras `cmake -S docs/tutorials -B build/tutorials -G Ninja && cmake --build build/tutorials`).

## 6. Qué verás

Dos tareas de ejemplo ("Learn uikit" ya marcada y "Build my first app"), "1 pending" abajo a la izquierda y el botón
**Remove done** a la derecha. Escribe algo y pulsa Intro: aparece una tarea nueva y el recuento sube. Marca una casilla: el
recuento baja. Pulsa **Remove done**: desaparecen las marcadas.

## 7. Prueba a cambiar...

1. Un botón **Clear all** que borre todas: dentro de la última `HStack`, antes de `clearDone`, añade
   `Button("Clear all").onClick([tasks, rebuild]() mutable { tasks->clear(); rebuild(); })`.
2. Cambia el texto de ejemplo de las tareas iniciales, o déjalas vacías (`std::vector<Task>{}`).
3. Cambia `.height(250)` por `.height(120)` y añade 6 tareas: verás el scroll.
4. Cambia `"New task"` (el texto de ayuda o *placeholder* del campo) por lo que quieras.

## 8. Si algo falla

* **Pulsar Add no hace nada**: la caja está vacía (el programa lo ignora a propósito).
* **`no match for call to ... lambda`**: falta `mutable` en una lambda que modifica algo capturado; ver [tutorial 2](02-contador.md#8-si-algo-falla).
* **Fallo de segmentación (*Segmentation fault*) al cerrar o al pulsar**: casi siempre es un dato que ya no existe. Por eso la lista es un
  `shared_ptr`. Si la guardas en una variable normal y capturas con `&`, puede dejar de existir antes que el callback.
* **La lista no se actualiza**: ¿cambiaste `tasks` pero no llamaste a `rebuild()`?

## 9. Lo que has aprendido

* Guarda los datos en un solo sitio (un `std::vector`) y deja que la pantalla los refleje.
* Un bucle `for` recorre una lista; `rebuild` rehace las filas a partir de los datos.
* Un `shared_ptr` mantiene vivo un dato mientras haya callbacks que lo necesiten.

[Índice](../README.md) | Anterior: [Tutorial 2](02-contador.md) | Siguiente: [Tutorial 4: Conversor de unidades](04-conversor-de-unidades.md)
