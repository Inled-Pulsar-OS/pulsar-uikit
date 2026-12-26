# Tutorial 2: Un contador

**Qué conseguirás:** una ventana con un número y botones que lo suben, lo bajan y lo ponen a cero. Aquí aprenderás la
idea más importante de toda interfaz: **reaccionar a lo que hace el usuario**.

![El contador con los botones Subtract, Add y Reset](../../images/tutorials/02-counter.png)

## 1. Objetivo

Un número grande en el centro y tres botones. Cada clic cambia el número. Es el "hola mundo" de las apps interactivas.

## 2. Conceptos nuevos

Esta página tiene más conceptos de lo normal; ve despacio, no hace falta entenderlo todo a la primera.

* Un [botón (Button)](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABButton%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[button|botón (Button)]]--> es un widget que se puede pulsar.
* Un [evento](https://www.google.com/search?udm=50&q=Soy%20nuevo%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABevento%C2%BB%3F%20Expl%C3%ADcalo%20con%20palabras%20sencillas%2C%20una%20analog%C3%ADa%20y%20un%20ejemplo%20corto. "Explícamelo con la IA de Google (AI Mode)")<!--[[event|evento]]--> es "algo que ha pasado": un clic, una tecla, mover el ratón. El programa no se queda mirando
  el ratón; es uikit quien se entera y nos avisa.
* Un [callback](https://www.google.com/search?udm=50&q=Soy%20nuevo%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABcallback%C2%BB%3F%20Expl%C3%ADcalo%20con%20palabras%20sencillas%2C%20una%20analog%C3%ADa%20y%20un%20ejemplo%20corto. "Explícamelo con la IA de Google (AI Mode)")<!--[[callback|callback]]--> es una función que tú **entregas** para que otro la llame **cuando ocurra algo**. Es como dejarle tu
  teléfono a una amiga: "llámame cuando llegues". Aquí: "llama a esta función cuando pulsen el botón".
* Una [lambda](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABlambda%C2%BB%20en%20C%2B%2B%3F%20Expl%C3%ADcalo%20paso%20a%20paso%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20un%20ejemplo%20corto%20de%20c%C3%B3digo. "Explícamelo con la IA de Google (AI Mode)")<!--[[lambda|lambda]]--> es una función pequeña **sin nombre**, escrita en el mismo sitio donde se usa. Es la forma habitual
  de escribir callbacks.
* Una [captura](https://www.google.com/search?udm=50&q=Quiero%20aprender%20C%2B%2B%20desde%20cero%3A%20expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABcaptura%C2%BB%2C%20para%20qu%C3%A9%20sirve%20y%20mu%C3%A9strame%20un%20ejemplo%20m%C3%ADnimo%20comentado%20l%C3%ADnea%20a%20l%C3%ADnea. "Explícamelo con la IA de Google (AI Mode)")<!--[[capture|captura]]--> es la lista entre corchetes `[ ]` al principio de una lambda: lo que la lambda "se lleva
  consigo" de fuera.
* El [estado](https://www.google.com/search?udm=50&q=Soy%20nuevo%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABestado%C2%BB%3F%20Expl%C3%ADcalo%20con%20palabras%20sencillas%2C%20una%20analog%C3%ADa%20y%20un%20ejemplo%20corto. "Explícamelo con la IA de Google (AI Mode)")<!--[[state|estado]]--> es lo que el programa recuerda (aquí, el número). En uikit es una [variable](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABvariable%C2%BB%20en%20C%2B%2B%3F%20Expl%C3%ADcalo%20paso%20a%20paso%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20un%20ejemplo%20corto%20de%20c%C3%B3digo. "Explícamelo con la IA de Google (AI Mode)")<!--[[variable|variable]]--> normal.
* Un [asa (handle)](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABasa%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[handle|asa (handle)]]--> es lo que devuelve, por ejemplo, `Label(...)`: un objeto pequeño que **apunta** al widget real. Copiar
  el asa no copia el widget: las dos copias manejan el mismo.
* Una [HStack](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABHStack%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[hstack|HStack]]--> apila widgets en horizontal (como una fila de botones).
* Una [función](https://www.google.com/search?udm=50&q=Quiero%20aprender%20C%2B%2B%20desde%20cero%3A%20expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABfunci%C3%B3n%C2%BB%2C%20para%20qu%C3%A9%20sirve%20y%20mu%C3%A9strame%20un%20ejemplo%20m%C3%ADnimo%20comentado%20l%C3%ADnea%20a%20l%C3%ADnea. "Explícamelo con la IA de Google (AI Mode)")<!--[[function|función]]--> es un trozo de código con nombre que puedes llamar las veces que quieras.

## 3. El código completo

El archivo está en [`docs/tutorials/code/02-counter.cpp`](../../tutorials/code/02-counter.cpp).

<!-- example: docs/tutorials/code/02-counter.cpp -->
```cpp
// Tutorial 2: Un contador. Botones que cambian un número.
#include <string>  // Para std::string y std::to_string.

#include <uikit/uikit.hpp>

using namespace uikit;

int main() {
    App app("tutorial-counter", "es.example.TutorialCounter");
    auto& window = app.createWindow({.title = "Counter", .width = 320, .height = 220});

    // El ESTADO del programa: una variable normal que recuerda el número. Empieza en 0.
    int count = 0;

    // El texto que enseña el número. .verbatim() = "esto son datos, no lo traduzcas".
    auto number = Label("0").font(TextStyle::LargeTitle).verbatim();

    // Una función pequeña que pone en pantalla el valor actual de count.
    auto show = [&count, number]() mutable { number.setText(std::to_string(count)); };
    // [&count, number] = la lambda "se lleva" count por referencia (el original) y number por copia (otro asa al mismo texto).

    // Cada botón recibe un callback: una función que uikit llamará cuando lo pulses.
    auto minus = Button("Subtract").onClick([&count, show]() mutable { --count; show(); });
    auto plus = Button("Add").style(ButtonStyle::Prominent).onClick([&count, show]() mutable { ++count; show(); });
    auto reset = Button("Reset").onClick([&count, show]() mutable { count = 0; show(); });

    // Colocamos todo: el número arriba; debajo, los tres botones en fila (HStack).
    window.setContent(VStack({number, HStack({minus, plus, reset}).spacing(8)})
                          .spacing(16)
                          .align(Alignment::Center)
                          .padding(24));
    return app.run();
}
```

## 4. Qué hace, paso a paso

### El estado

`int count = 0;` es una variable entera. **Es el estado**: lo único que el programa necesita recordar. La pantalla no
guarda el número: solo lo *enseña*. El dato verdadero vive en `count`.

### El texto que muestra el número

`auto number = Label("0")...` crea el texto. `number` es un **asa**: no es el texto en sí, es algo así como el mando a
distancia de ese texto. Más adelante usamos `number.setText("5")` para cambiar lo que dice. `.verbatim()` avisa a
uikit de que este texto son datos (un número) y que no debe intentar traducirlo.

### La función `show`

```cpp
auto show = [&count, number]() mutable { number.setText(std::to_string(count)); };
```

Despacio. Es una lambda<!--[[lambda|lambda]]--> guardada en una variable llamada `show`.

* `[&count, number]` es la **captura**. La lambda se ejecutará más tarde, cuando `main` ya haya seguido su camino, así que
  necesita llevarse lo que va a usar. `&count` significa "llévate la variable **original**" (la `&` es por
  [referencia](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABreferencia%C2%BB%20en%20programaci%C3%B3n%20con%20C%2B%2B%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[reference|referencia]]-->): si `count` cambia fuera, la lambda lo ve. `number` sin `&` significa "llévate una **copia**
  del asa", y como copiar un asa es barato y apunta al mismo texto, funciona igual.
* `()` es la lista de datos que recibe (ninguno).
* `mutable` nos deja usar `number.setText(...)`, que *modifica* el texto. Sin `mutable`, C++ trata las copias
  capturadas como de solo lectura y da un error (lo verás abajo en "Si algo falla").
* `std::to_string(count)` convierte el número en texto, porque un `Label` enseña texto.

Resumen: `show()` pone en pantalla el valor actual de `count`.

### Los botones y sus callbacks

```cpp
auto plus = Button("Add").style(ButtonStyle::Prominent).onClick([&count, show]() mutable { ++count; show(); });
```

`.onClick(...)` recibe un callback<!--[[callback|callback]]-->: la lambda. uikit la **guarda** y no la ejecuta ahora. Cuando alguien pulsa el
botón, uikit nota el evento<!--[[event|evento]]--> y llama a la lambda. Dentro hacemos dos cosas, siempre las mismas:

1. cambiar el estado (`++count` suma 1);
2. llamar a `show()` para que la pantalla lo refleje.

Esa receta ("cambia el dato, actualiza la pantalla") la usarás en cada app.
`.style(ButtonStyle::Prominent)` solo pinta el botón de color de acento para destacarlo.

### Colocar todo

`HStack({minus, plus, reset})` pone los tres botones en fila; `VStack({number, ...})` pone el número encima.
`.align(Alignment::Center)` los centra. Al final `return app.run();` arranca el [bucle de eventos](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABbucle%20de%20eventos%C2%BB%20en%20inform%C3%A1tica%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[event-loop|bucle de eventos]]-->
de siempre.

```
Window
└── VStack
    ├── Label "0"
    └── HStack
        ├── Button Subtract
        ├── Button Add
        └── Button Reset
```

## Mini diccionario de C++ de este programa

Palabras que ya has usado sin darte cuenta:

* `int count = 0;`: `int` es un [número entero](https://www.google.com/search?udm=50&q=Quiero%20aprender%20C%2B%2B%20desde%20cero%3A%20expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABentero%C2%BB%2C%20para%20qu%C3%A9%20sirve%20y%20mu%C3%A9strame%20un%20ejemplo%20m%C3%ADnimo%20comentado%20l%C3%ADnea%20a%20l%C3%ADnea. "Explícamelo con la IA de Google (AI Mode)")<!--[[integer|número entero]]--> (sin decimales).
* `auto number = ...`: [auto](https://www.google.com/search?udm=50&q=Quiero%20aprender%20C%2B%2B%20desde%20cero%3A%20expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABauto%C2%BB%2C%20para%20qu%C3%A9%20sirve%20y%20mu%C3%A9strame%20un%20ejemplo%20m%C3%ADnimo%20comentado%20l%C3%ADnea%20a%20l%C3%ADnea. "Explícamelo con la IA de Google (AI Mode)")<!--[[auto|auto]]--> le dice al compilador "averigua tú el tipo de esta variable".
* `std::string` / `std::to_string`: [std::string](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABstd%3A%3Astring%C2%BB%20en%20programaci%C3%B3n%20con%20C%2B%2B%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[std-string|std::string]]--> es el tipo de C++ para guardar texto.
* `Alignment::Center`, `ButtonStyle::Prominent`: son valores de un [enum](https://www.google.com/search?udm=50&q=Quiero%20aprender%20C%2B%2B%20desde%20cero%3A%20expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABenumeraci%C3%B3n%C2%BB%2C%20para%20qu%C3%A9%20sirve%20y%20mu%C3%A9strame%20un%20ejemplo%20m%C3%ADnimo%20comentado%20l%C3%ADnea%20a%20l%C3%ADnea. "Explícamelo con la IA de Google (AI Mode)")<!--[[enum|enum]]-->, una lista cerrada de opciones con nombre.
* `VStack({number, HStack(...)})`: las llaves `{ ... }` forman una [lista de inicialización](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABlista%20de%20inicializaci%C3%B3n%C2%BB%20en%20programaci%C3%B3n%20con%20C%2B%2B%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[initializer-list|lista de inicialización]]-->: la lista de hijos que le pasas a la pila.
* `return app.run();`: [el valor que devuelve](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABvalor%20de%20retorno%C2%BB%20en%20programaci%C3%B3n%20con%20C%2B%2B%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[return-value|el valor que devuelve]]--> `main` es el "código de salida" del programa; `0` significa que todo fue bien.
* El archivo [CMakeLists.txt](https://www.google.com/search?udm=50&q=Soy%20principiante%20y%20uso%20Linux%20%28Arch%20o%20Debian%29.%20Expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABCMakeLists.txt%C2%BB%2C%20para%20qu%C3%A9%20sirve%20al%20programar%20y%20c%C3%B3mo%20se%20usa%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[cmakelists|CMakeLists.txt]]--> de la receta de abajo es la lista de instrucciones para CMake.

## 5. Compilar y ejecutar

En una carpeta nueva, guarda el código como `main.cpp` y esta receta como `CMakeLists.txt`:

```cmake
cmake_minimum_required(VERSION 3.21)
project(contador CXX)
find_package(uikit REQUIRED)
add_executable(contador main.cpp)
target_link_libraries(contador PRIVATE uikit::uikit)
```

```sh
cmake -S . -B build -G Ninja
cmake --build build
./build/contador
```

O, desde el repositorio: `cmake -S docs/tutorials -B build/tutorials -G Ninja && cmake --build build/tutorials && ./build/tutorials/tutorial-02-counter`.

## 6. Qué verás

Una ventana con un `0` grande y tres botones: **Subtract** (restar), **Add** (azul, sumar) y **Reset**. Pulsa **Add**
tres veces y verás `3`; **Reset** vuelve a `0`. Con el teclado: Tab pasa de botón en botón y Espacio o Intro
"pulsa" el que tiene el foco.

## 7. Prueba a cambiar...

1. Que **Add** sume de cinco en cinco: cambia `++count;` por `count += 5;` en el botón Add.
2. Que no baje de cero: en Subtract, cambia `--count;` por `if (count > 0) --count;`.
3. Un botón nuevo "Double" que duplique: añade `Button("Double").onClick([&count, show]() mutable { count *= 2; show(); })`
   dentro de la `HStack`, entre `plus` y `reset`.
4. Cambia `TextStyle::LargeTitle` por `TextStyle::Title2` y mira el número encogerse.

## 8. Si algo falla

Los fallos son de dos tipos: los [errores de compilación](https://www.google.com/search?udm=50&q=Soy%20principiante%20y%20uso%20Linux%20%28Arch%20o%20Debian%29.%20Expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABerror%20de%20compilaci%C3%B3n%C2%BB%2C%20para%20qu%C3%A9%20sirve%20al%20programar%20y%20c%C3%B3mo%20se%20usa%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[compile-error|errores de compilación]]--> (el compilador se niega a crear el programa y te dice la línea) y los [errores en tiempo de ejecución](https://www.google.com/search?udm=50&q=Soy%20nuevo%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABerror%20en%20ejecuci%C3%B3n%C2%BB%3F%20Expl%C3%ADcalo%20con%20palabras%20sencillas%2C%20una%20analog%C3%ADa%20y%20un%20ejemplo%20corto. "Explícamelo con la IA de Google (AI Mode)")<!--[[runtime-error|errores en tiempo de ejecución]]--> (el programa arranca pero algo sale mal mientras corre). Empieza siempre por el **primer** mensaje de error: los siguientes suelen ser consecuencia de ese.

* **`no match for call to '(const main()::<lambda()>) ()'`** (en español, *no hay coincidencia para la llamada*): te
  has olvidado de `mutable` en una lambda que llama a `show()` o a `setText`. Añade `mutable` justo después de `()`.
* **La app se cierra a medias o hace cosas raras al pulsar**: ¿capturaste por referencia (`&`) una variable que ya no existe
  cuando se pulsa? Aquí `count` vive dentro de `main`, que sigue en marcha durante `run()`, así que es seguro; con variables
  que desaparecen antes, captura **por copia**.
* **Pulsas y no pasa nada**: ¿cambiaste `count` pero se te olvidó llamar a `show()`? El dato cambia, pero nadie ha
  actualizado el texto.
* **`'Lable' was not declared`** y otras erratas: ver [Tutorial 1](01-hola-mundo.md#8-si-algo-falla).

## 9. Lo que has aprendido

* El estado es una variable; la pantalla solo lo muestra.
* Un callback es una función que entregas para que se ejecute cuando ocurra un evento.
* Una lambda con captura es la forma corta de escribir un callback que necesita datos de fuera.
* Los asas (`Label`, `Button`...) se copian barato y siguen apuntando al mismo widget.

En [Conceptos: estado y eventos](../conceptos/03-estado-y-eventos.md) lo miramos con más calma.

[Índice](../README.md) | Anterior: [Tutorial 1](01-hola-mundo.md) | Siguiente: [Tutorial 3: Lista de tareas](03-lista-de-tareas.md)
