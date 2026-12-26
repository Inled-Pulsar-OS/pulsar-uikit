# Tutorial 1: Hola, mundo

**Qué conseguirás:** abrir tu primera ventana con uikit y entender, línea a línea, por qué aparece.

![La ventana "Hello" con el texto "Hello, world!"](../../images/tutorials/01-hello.png)

## 1. Objetivo

Un programa que abre una ventana pequeña con un texto grande. Es corto a propósito: casi todo lo que verás aquí
aparece en **todas** las apps que hagas después.

## 2. Conceptos nuevos

* Una [aplicación (App)](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABaplicaci%C3%B3n%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[app|aplicación (App)]]--> es el programa entero en marcha. En uikit hay un objeto llamado `App` que es como el
  director de una orquesta: guarda las ventanas y atiende lo que hace el usuario.
* Una [ventana](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABventana%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[window|ventana]]--> es el rectángulo con barra de título que ves en el escritorio. Tu `App` crea las ventanas.
* Un [widget](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABwidget%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[widget|widget]]--> es cada pieza de la interfaz: un texto, un botón, una casilla. Una ventana está llena de widgets
  como una pared está hecha de ladrillos.
* Una [VStack](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABVStack%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[vstack|VStack]]--> es un widget que **apila** otros widgets uno debajo de otro (la V es de vertical).
* Un [Label](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABLabel%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[label|Label]]--> es un widget que muestra un texto que el usuario no puede editar.
* Un [margen (padding)](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABrelleno%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[padding|margen (padding)]]--> es el espacio vacío alrededor del contenido, para que no se pegue al borde.
* [main](https://www.google.com/search?udm=50&q=Quiero%20aprender%20C%2B%2B%20desde%20cero%3A%20expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABfunci%C3%B3n%20main%C2%BB%2C%20para%20qu%C3%A9%20sirve%20y%20mu%C3%A9strame%20un%20ejemplo%20m%C3%ADnimo%20comentado%20l%C3%ADnea%20a%20l%C3%ADnea. "Explícamelo con la IA de Google (AI Mode)")<!--[[main-function|main]]--> es la función por la que empieza cualquier programa en [C++](https://www.google.com/search?udm=50&q=Quiero%20aprender%20C%2B%2B%20desde%20cero%3A%20expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABC%2B%2B%C2%BB%2C%20para%20qu%C3%A9%20sirve%20y%20mu%C3%A9strame%20un%20ejemplo%20m%C3%ADnimo%20comentado%20l%C3%ADnea%20a%20l%C3%ADnea. "Explícamelo con la IA de Google (AI Mode)")<!--[[cpp|C++]]-->.

## 3. El código completo

El archivo está en [`docs/tutorials/code/01-hello.cpp`](../../tutorials/code/01-hello.cpp). Cada línea lleva su comentario
(lo que va detrás de `//` lo ignora el [compilador](https://www.google.com/search?udm=50&q=Soy%20principiante%20y%20uso%20Linux%20%28Arch%20o%20Debian%29.%20Expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABcompilador%C2%BB%2C%20para%20qu%C3%A9%20sirve%20al%20programar%20y%20c%C3%B3mo%20se%20usa%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[compiler|compilador]]-->: es una nota para personas).

<!-- example: docs/tutorials/code/01-hello.cpp -->
```cpp
// Tutorial 1: Hola, mundo. Una ventana con un texto.
#include <uikit/uikit.hpp>  // Trae todo uikit: ventanas, botones, textos...

using namespace uikit;  // Así escribimos Label y no uikit::Label.

int main() {  // Todo programa en C++ empieza aquí.
    // La App es el "director de orquesta": guarda las ventanas y atiende al usuario.
    App app("tutorial-hello", "es.example.TutorialHello");

    // Pedimos una ventana: título y tamaño en puntos. Nos devuelve una referencia (&) a ella.
    auto& window = app.createWindow({.title = "Hello", .width = 360, .height = 200});

    // Contenido: una pila vertical con un texto grande, con 24 puntos de margen alrededor.
    window.setContent(VStack({Label("Hello, world!").font(TextStyle::Title1)}).padding(24));

    return app.run();  // Abre la ventana y espera hasta que la cierres. Devuelve 0 si todo fue bien.
}
```

## 4. Qué hace, paso a paso

1. `#include <uikit/uikit.hpp>` es un [#include](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABinclude%C2%BB%20en%20programaci%C3%B3n%20con%20C%2B%2B%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[include|#include]]-->: pega aquí el contenido de otro archivo, una
   [cabecera](https://www.google.com/search?udm=50&q=Quiero%20aprender%20C%2B%2B%20desde%20cero%3A%20expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABcabecera%C2%BB%2C%20para%20qu%C3%A9%20sirve%20y%20mu%C3%A9strame%20un%20ejemplo%20m%C3%ADnimo%20comentado%20l%C3%ADnea%20a%20l%C3%ADnea. "Explícamelo con la IA de Google (AI Mode)")<!--[[header|cabecera]]--> que *describe* lo que uikit sabe hacer. Sin esta línea el compilador no conocería `Label`.
2. `using namespace uikit;` abre un [espacio de nombres](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABespacio%20de%20nombres%C2%BB%20en%20C%2B%2B%3F%20Expl%C3%ADcalo%20paso%20a%20paso%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20un%20ejemplo%20corto%20de%20c%C3%B3digo. "Explícamelo con la IA de Google (AI Mode)")<!--[[namespace|espacio de nombres]]-->. Todo lo de uikit vive en una "carpeta" llamada
   `uikit`; con esta línea no hace falta escribir `uikit::` delante de cada nombre.
3. `int main()` es el punto de entrada. Cuando ejecutas el programa, el sistema llama a esta función. Devuelve un
   número entero (`int`): `0` significa "todo fue bien".
4. `App app("tutorial-hello", "es.example.TutorialHello");` crea la app. Es una [variable](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABvariable%C2%BB%20en%20C%2B%2B%3F%20Expl%C3%ADcalo%20paso%20a%20paso%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20un%20ejemplo%20corto%20de%20c%C3%B3digo. "Explícamelo con la IA de Google (AI Mode)")<!--[[variable|variable]]--> llamada `app` de tipo `App`.
   El primer texto es un nombre interno (sirve, por ejemplo, para guardar ajustes). El segundo es el
   [identificador de la app](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABid%20de%20la%20aplicaci%C3%B3n%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[app-id|identificador de la app]]-->, escrito al estilo [DNS inverso](https://www.google.com/search?udm=50&q=Soy%20nuevo%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABDNS%20inverso%C2%BB%3F%20Expl%C3%ADcalo%20con%20palabras%20sencillas%2C%20una%20analog%C3%ADa%20y%20un%20ejemplo%20corto. "Explícamelo con la IA de Google (AI Mode)")<!--[[reverse-dns|DNS inverso]]-->: el escritorio lo usa para saber
   qué icono ponerle.
5. `auto& window = app.createWindow({...})` le pide a la app una ventana. Entre llaves se escriben las
   opciones por nombre (`.title`, `.width`, `.height`), una forma de decir "título es esto, ancho es esto"
   que se llama [inicializador con nombre](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABinicializador%20con%20nombres%C2%BB%20en%20C%2B%2B%3F%20Expl%C3%ADcalo%20paso%20a%20paso%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20un%20ejemplo%20corto%20de%20c%C3%B3digo. "Explícamelo con la IA de Google (AI Mode)")<!--[[designated-initializer|inicializador con nombre]]-->. Las medidas están en [puntos](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABpunto%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[point|puntos]]-->, no en
   píxeles: así la ventana se ve igual de grande en pantallas normales y en pantallas muy nítidas.
   `auto` significa "deduce tú el tipo" y `&` significa que `window` **es la ventana misma**, no una copia
   (es una [referencia](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABreferencia%C2%BB%20en%20programaci%C3%B3n%20con%20C%2B%2B%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[reference|referencia]]-->).
6. `window.setContent(...)` dice qué hay dentro de la ventana. Aquí ponemos una `VStack` con un solo hijo, un
   `Label`. `.font(TextStyle::Title1)` y `.padding(24)` son [modificadores](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABmodificador%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[modifier|modificadores]]-->: se escriben uno detrás de otro
   (una [interfaz fluida](https://www.google.com/search?udm=50&q=Quiero%20aprender%20C%2B%2B%20desde%20cero%3A%20expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABAPI%20encadenada%C2%BB%2C%20para%20qu%C3%A9%20sirve%20y%20mu%C3%A9strame%20un%20ejemplo%20m%C3%ADnimo%20comentado%20l%C3%ADnea%20a%20l%C3%ADnea. "Explícamelo con la IA de Google (AI Mode)")<!--[[fluent-api|interfaz fluida]]-->) y cada uno cambia un detalle.
7. `return app.run();` es el momento mágico. `run` abre la ventana y entra en el [bucle de eventos](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABbucle%20de%20eventos%C2%BB%20en%20inform%C3%A1tica%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[event-loop|bucle de eventos]]-->:
   una espera infinita en la que el programa atiende clics, teclas y redibujados, hasta que cierras la última
   ventana. Mientras tanto, el programa "está en `run`".

La estructura se queda así, como una muñeca rusa:

```
App
└── Window "Hello"
    └── VStack  (padding 24)
        └── Label "Hello, world!"
```

Esto se llama [árbol de widgets](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%AB%C3%A1rbol%20de%20widgets%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[widget-tree|árbol de widgets]]--> y lo explicamos en [Conceptos: el árbol de widgets](../conceptos/01-arbol-de-widgets.md).

## 5. Compilar y ejecutar

Si todavía no tienes las herramientas, sigue antes [Instalar](../empieza/instalar.md) y [Tu primera app](../empieza/primera-app.md).

**Opción A: tu propia carpeta.** Crea una carpeta con dos archivos. `main.cpp` es el código de arriba. `CMakeLists.txt`
es la receta para [CMake](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABcmake%C2%BB%20en%20Linux%20cuando%20desarrollo%20programas%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20los%20comandos%20m%C3%A1s%20b%C3%A1sicos%20de%20ejemplo. "Explícamelo con la IA de Google (AI Mode)")<!--[[cmake|CMake]]--> (explicada en [Tu primera app](../empieza/primera-app.md)):

```cmake
cmake_minimum_required(VERSION 3.21)
project(hola CXX)
find_package(uikit REQUIRED)
add_executable(hola main.cpp)
target_link_libraries(hola PRIVATE uikit::uikit)
```

```sh
cmake -S . -B build -G Ninja     # prepara (configura) el proyecto en la carpeta build
cmake --build build              # compila
./build/hola                     # ejecuta
```

**Opción B: la carpeta de tutoriales** del repositorio, que compila todos a la vez:

```sh
cmake -S docs/tutorials -B build/tutorials -G Ninja
cmake --build build/tutorials
./build/tutorials/tutorial-01-hello
```

## 6. Qué verás

Una ventana de 360x200 puntos con el título "Hello" y el texto grande "Hello, world!" arriba a la izquierda. Se puede
mover, redimensionar y cerrar. Al cerrarla, el programa termina solo.

## 7. Prueba a cambiar...

Cada cambio se ha compilado de verdad. Vuelve a compilar después de cada uno (`cmake --build build`).

1. Cambia `TextStyle::Title1` por `TextStyle::LargeTitle`: el texto se hace aún más grande.
2. Añade un segundo texto: `VStack({Label("Hello, world!").font(TextStyle::Title1), Label("My first window").secondary()})`.
   `.secondary()` lo pinta en un gris más suave.
3. Cambia `.padding(24)` por `.padding(60)` y mira cómo se aleja del borde.
4. Cambia `.width = 360` por `.width = 600`: la ventana nace más ancha.

## 8. Si algo falla

* **`expected ';' before '}' token`**: te falta un punto y coma al final de una línea. El compilador señala el sitio
  *después* de donde falta; mira la línea anterior a la que indica.
* **`'Lable' was not declared in this scope`** (o *no se declaró en este ámbito*): has escrito mal un nombre (`Lable` en
  vez de `Label`). C++ distingue mayúsculas de minúsculas y no perdona erratas.
* **`fatal error: uikit/uikit.hpp: No such file or directory`**: el compilador no encuentra uikit. Comprueba que está
  instalado ([Instalar](../empieza/instalar.md)) y que compilas con CMake, que le dice dónde buscar.
* **`Could not find a package configuration file provided by "uikit"`**: CMake no encuentra uikit; lo mismo. Si lo
  tienes en otra carpeta, indícala con `-DCMAKE_PREFIX_PATH=/ruta/de/instalación`.
* La ventana no aparece y no hay error: ¿estás en una sesión sin pantalla (por ejemplo por SSH)? uikit necesita un escritorio.

## 9. Lo que has aprendido

Un programa uikit siempre es: crear una `App`, pedirle una ventana, ponerle contenido y llamar a `run`. El contenido es
un árbol de widgets.

[Índice](../README.md) | Siguiente: [Tutorial 2: Un contador](02-contador.md)
