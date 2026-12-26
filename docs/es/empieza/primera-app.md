# Tu primera app, paso a paso

**Lo que te llevas de esta página:** una ventana tuya en pantalla, compilada por ti desde cero, y la comprensión de qué hace cada línea de los dos archivos que la forman. Además sabrás leer los errores más típicos.

[Índice](../README.md) · [Anterior: Instalar uikit](instalar.md) · Siguiente: [Tutorial 1, Hola mundo](../tutoriales/01-hola-mundo.md)

Necesitas uikit instalado ([Instalar uikit](instalar.md)) y una [terminal](https://www.google.com/search?udm=50&q=Soy%20principiante%20y%20uso%20Linux%20%28Arch%20o%20Debian%29.%20Expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABterminal%C2%BB%2C%20para%20qu%C3%A9%20sirve%20al%20programar%20y%20c%C3%B3mo%20se%20usa%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[terminal|terminal]]-->.

## Qué vamos a hacer

Un programa en [C++](https://www.google.com/search?udm=50&q=Quiero%20aprender%20C%2B%2B%20desde%20cero%3A%20expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABC%2B%2B%C2%BB%2C%20para%20qu%C3%A9%20sirve%20y%20mu%C3%A9strame%20un%20ejemplo%20m%C3%ADnimo%20comentado%20l%C3%ADnea%20a%20l%C3%ADnea. "Explícamelo con la IA de Google (AI Mode)")<!--[[cpp|C++]]--> no es un archivo que "se abre": primero hay que **compilarlo**, es decir, traducir tu código (texto que entiendes tú) a un archivo ejecutable (que entiende el procesador). Lo hace un [compilador](https://www.google.com/search?udm=50&q=Soy%20principiante%20y%20uso%20Linux%20%28Arch%20o%20Debian%29.%20Expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABcompilador%C2%BB%2C%20para%20qu%C3%A9%20sirve%20al%20programar%20y%20c%C3%B3mo%20se%20usa%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[compiler|compilador]]-->. Como un programa real tiene muchas piezas, usamos una herramienta que dirige al compilador: [cmake](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABcmake%C2%BB%20en%20Linux%20cuando%20desarrollo%20programas%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20los%20comandos%20m%C3%A1s%20b%C3%A1sicos%20de%20ejemplo. "Explícamelo con la IA de Google (AI Mode)")<!--[[cmake|cmake]]-->.

Necesitamos dos archivos en una carpeta:

```
hola/
├── main.cpp          <- tu programa (qué hace)
└── CMakeLists.txt    <- las instrucciones para construirlo (cómo se compila)
```

## Paso 1: crea la carpeta

```sh
mkdir hola
cd hola
```

`mkdir` crea una carpeta y `cd` entra en ella. A partir de aquí todo ocurre dentro de `hola`.

## Paso 2: el programa, `main.cpp`

Crea un archivo llamado `main.cpp` con tu editor de texto favorito y pega esto. Cada línea lleva su comentario: lo que viene después de `//` es una nota para humanos, el compilador lo ignora.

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

Resumido en palabras:

1. `#include <uikit/uikit.hpp>` le dice al compilador "necesito lo que define uikit". Es como abrir la caja de piezas antes de empezar a construir. Un archivo `.hpp` con definiciones se llama [cabecera](https://www.google.com/search?udm=50&q=Quiero%20aprender%20C%2B%2B%20desde%20cero%3A%20expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABcabecera%C2%BB%2C%20para%20qu%C3%A9%20sirve%20y%20mu%C3%A9strame%20un%20ejemplo%20m%C3%ADnimo%20comentado%20l%C3%ADnea%20a%20l%C3%ADnea. "Explícamelo con la IA de Google (AI Mode)")<!--[[header|cabecera]]-->.
2. `using namespace uikit;` evita escribir `uikit::` delante de cada pieza. Un [espacio de nombres](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABespacio%20de%20nombres%C2%BB%20en%20C%2B%2B%3F%20Expl%C3%ADcalo%20paso%20a%20paso%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20un%20ejemplo%20corto%20de%20c%C3%B3digo. "Explícamelo con la IA de Google (AI Mode)")<!--[[namespace|espacio de nombres]]--> es una "carpeta" de nombres para que dos librerías no choquen.
3. `int main()` es la [función principal](https://www.google.com/search?udm=50&q=Quiero%20aprender%20C%2B%2B%20desde%20cero%3A%20expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABfunci%C3%B3n%20main%C2%BB%2C%20para%20qu%C3%A9%20sirve%20y%20mu%C3%A9strame%20un%20ejemplo%20m%C3%ADnimo%20comentado%20l%C3%ADnea%20a%20l%C3%ADnea. "Explícamelo con la IA de Google (AI Mode)")<!--[[main-function|función principal]]-->: el punto donde el sistema empieza a ejecutar tu programa.
4. `App app(...)` crea la [aplicación](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABaplicaci%C3%B3n%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[app|aplicación]]--> (una por programa).
5. `app.createWindow(...)` crea una [ventana](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABventana%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[window|ventana]]--> con título y tamaño. Los valores `{.title = ..., .width = ...}` son [inicializadores con nombre](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABinicializador%20con%20nombres%C2%BB%20en%20C%2B%2B%3F%20Expl%C3%ADcalo%20paso%20a%20paso%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20un%20ejemplo%20corto%20de%20c%C3%B3digo. "Explícamelo con la IA de Google (AI Mode)")<!--[[designated-initializer|inicializadores con nombre]]-->: dices el nombre de cada opción y su valor, así se lee solo.
6. `window.setContent(...)` pone dentro de la ventana un [widget](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABwidget%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[widget|widget]]-->. Aquí una `VStack` (pila vertical) que contiene una `Label` (texto) y deja 24 puntos de margen (`padding(24)`).
7. `return app.run();` arranca el [bucle de eventos](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABbucle%20de%20eventos%C2%BB%20en%20inform%C3%A1tica%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[event-loop|bucle de eventos]]-->: abre la ventana y atiende al ratón y al teclado hasta que la cierres. Cuando termina, devuelve un número que el sistema recibe como "código de salida" (0 = todo bien).

## Paso 3: las instrucciones, `CMakeLists.txt`

Crea otro archivo, en la misma carpeta, llamado exactamente `CMakeLists.txt` (con esas mayúsculas):

<!-- example: docs/tutorials/first-app/CMakeLists.txt -->
```cmake
# Versión mínima de CMake que entiende este archivo.
cmake_minimum_required(VERSION 3.21)

# El nombre del proyecto y el lenguaje (CXX = C++).
project(hello CXX)

# Busca uikit en el sistema. REQUIRED: si no está, para con un error claro.
find_package(uikit REQUIRED)

# Crea el programa "hello" a partir de main.cpp.
add_executable(hello main.cpp)

# Enlaza (une) el programa con la librería uikit.
target_link_libraries(hello PRIVATE uikit::uikit)
```

Línea a línea:

* `cmake_minimum_required(VERSION 3.21)`: "este archivo necesita CMake 3.21 o más nuevo". Si tu CMake es más viejo, avisa en vez de fallar de forma rara.
* `project(hello CXX)`: el nombre del proyecto (`hello`) y su lenguaje (`CXX` es como CMake llama a C++).
* `find_package(uikit REQUIRED)`: "busca la librería uikit en el sistema". uikit instala un archivo que CMake sabe leer (el [paquete de CMake](https://www.google.com/search?udm=50&q=Soy%20principiante%20y%20uso%20Linux%20%28Arch%20o%20Debian%29.%20Expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABfind_package%C2%BB%2C%20para%20qu%C3%A9%20sirve%20al%20programar%20y%20c%C3%B3mo%20se%20usa%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[find-package|paquete de CMake]]-->); gracias a él CMake aprende dónde están las cabeceras y la librería. `REQUIRED` significa "si no la encuentras, para y avísame".
* `add_executable(hello main.cpp)`: "fabrica un [ejecutable](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABejecutable%C2%BB%20en%20Linux%20cuando%20desarrollo%20programas%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20los%20comandos%20m%C3%A1s%20b%C3%A1sicos%20de%20ejemplo. "Explícamelo con la IA de Google (AI Mode)")<!--[[executable|ejecutable]]--> llamado `hello` a partir de `main.cpp`". Un [objetivo](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABobjetivo%20de%20CMake%C2%BB%20en%20Linux%20cuando%20desarrollo%20programas%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20los%20comandos%20m%C3%A1s%20b%C3%A1sicos%20de%20ejemplo. "Explícamelo con la IA de Google (AI Mode)")<!--[[target|objetivo]]--> es cada cosa que CMake sabe construir.
* `target_link_libraries(hello PRIVATE uikit::uikit)`: "une `hello` con la librería uikit". Esa unión se llama [enlazado](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABenlazado%C2%BB%20en%20Linux%20cuando%20desarrollo%20programas%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20los%20comandos%20m%C3%A1s%20b%C3%A1sicos%20de%20ejemplo. "Explícamelo con la IA de Google (AI Mode)")<!--[[linking|enlazado]]-->. Sin ella el programa compilaría, pero no sabría dónde están `App` o `Label` (lo verás en los errores más abajo). `uikit::uikit` es el nombre del objetivo que define uikit; `PRIVATE` quiere decir que la dependencia es un detalle interno de tu programa.

Más adelante, cuando quieras **empaquetar** una app (con su icono y su archivo `.desktop`) existe `uikit_app()`, que hace estas mismas cosas y alguna más. Está explicado en [Packaging](../../packaging.md) (en inglés); para aprender no hace falta.

## Paso 4: configura y compila

```sh
cmake -S . -B build -G Ninja
cmake --build build
```

* `cmake -S . -B build -G Ninja` es la **configuración**: CMake lee `CMakeLists.txt`, busca uikit y crea en una carpeta nueva, `build`, todo lo que hace falta para compilar. (`-S .` = el código está aquí; `-B build` = prepáralo en `build`; `-G Ninja` = usa [ninja](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABninja%C2%BB%20en%20Linux%20cuando%20desarrollo%20programas%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20los%20comandos%20m%C3%A1s%20b%C3%A1sicos%20de%20ejemplo. "Explícamelo con la IA de Google (AI Mode)")<!--[[ninja|ninja]]--> para compilar.) Esa carpeta es el [directorio de compilación](https://www.google.com/search?udm=50&q=Soy%20principiante%20y%20uso%20Linux%20%28Arch%20o%20Debian%29.%20Expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABcarpeta%20de%20compilaci%C3%B3n%C2%BB%2C%20para%20qu%C3%A9%20sirve%20al%20programar%20y%20c%C3%B3mo%20se%20usa%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[build-directory|directorio de compilación]]-->; puedes borrarla cuando quieras sin perder nada tuyo.
* `cmake --build build` es la **compilación**: ejecuta el compilador de verdad.

Esto es lo que imprimimos al ejecutarlo (los números de versión y rutas serán los de tu máquina):

```
-- The CXX compiler identification is GNU 16.2.1
-- Detecting CXX compiler ABI info
-- Detecting CXX compiler ABI info - done
-- Check for working CXX compiler: /usr/bin/c++ - skipped
-- Detecting CXX compile features
-- Detecting CXX compile features - done
-- Found PkgConfig: /usr/bin/pkg-config (found version "3.0.11")
-- Found Freetype: /usr/lib/libfreetype.so (found version "2.15.0")
-- Found OpenGL: /usr/lib/libOpenGL.so  found components: OpenGL
-- Checking for module 'wayland-client'
--   Found wayland-client, version 1.26.0
-- Configuring done (0.3s)
-- Generating done (0.0s)
-- Build files have been written to: /home/tu-usuario/hola/build
```

```
[1/2] Building CXX object CMakeFiles/hello.dir/main.cpp.o
[2/2] Linking CXX executable hello
```

Las dos líneas finales son los dos pasos de siempre: **compilar** (`Building`: de `main.cpp` sale un archivo intermedio `.o`) y **enlazar** (`Linking`: unir ese archivo con la librería uikit para obtener el ejecutable `hello`). Las líneas de `Found ...` son CMake comprobando las librerías que uikit necesita.

### Si uikit no está en el sistema

Si lo instalaste en una carpeta tuya (`~/uikit-local`, ver [Instalar uikit](instalar.md#4-instálalo)), dile a CMake dónde mirar:

```sh
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH=$HOME/uikit-local
cmake --build build
```

## Paso 5: ejecútalo

```sh
./build/hello
```

`./build/hello` significa "ejecuta el programa `hello` que está en la carpeta `build`". Se abre una ventana. En la terminal no sale nada mientras está abierta: es normal; cuando cierras la ventana, el programa termina y vuelve el cursor.

## Qué verás

![La ventana de Hola mundo: un texto grande "Hello, world!"](../../images/tutorials/first-app.png)

Una ventana de 360 por 200 puntos con el texto "Hello, world!" en grande y los tres botones de cerrar, minimizar y maximizar. Los colores siguen el modo claro u oscuro de tu escritorio. (Esta captura sale del propio programa, ejecutado en una sesión de pruebas aislada.)

## Errores típicos y cómo leerlos

Son mensajes reales: los hemos provocado a propósito y copiado de la pantalla. Tu compilador puede mostrarlos en tu idioma.

**Regla de oro para leer errores:** empieza por el **primero**. Los demás suelen ser consecuencia suya. Y fíjate en tres cosas: el nombre del archivo, el número de línea (`main.cpp:18:31` = línea 18, columna 31) y la palabra `error`.

### 1. CMake no encuentra uikit

Pasa si uikit no está instalado (o escribes mal el nombre). Lo reproducimos escribiendo `find_package(uikitt REQUIRED)`:

```
CMake Error at CMakeLists.txt:11 (find_package):
  By not providing "Finduikitt.cmake" in CMAKE_MODULE_PATH this project has
  asked CMake to find a package configuration file provided by "uikitt", but
  CMake did not find one.

  Could not find a package configuration file provided by "uikitt" with any
  of the following names:

    uikittConfig.cmake
    uikitt-config.cmake

  Add the installation prefix of "uikitt" to CMAKE_PREFIX_PATH or set
  "uikitt_DIR" to a directory containing one of the above files.
```

Cómo se lee: `CMakeLists.txt:11` te dice el archivo y la línea. La frase útil está al final: "Add the installation prefix ... to CMAKE_PREFIX_PATH". Soluciones: instala uikit, corrige el nombre, o pasa `-DCMAKE_PREFIX_PATH=<donde lo instalaste>`.

### 2. Una errata en el código

Escribimos `Lable` en vez de `Label`:

```
main.cpp:18:31: error: 'Lable' was not declared in this scope
   18 |     window.setContent(VStack({Lable("Hello, world!").font(TextStyle::Title1)}).padding(24));
      |                               ^~~~~
main.cpp:18:78: error: no matching function for call to 'uikit::VStack::VStack(<brace-enclosed initializer list>)'
```

"was not declared in this scope" = "esta palabra no existe aquí". El `^~~~~` señala dónde. El segundo error es el efecto en cadena del primero (como `Lable` no existe, la pila no sabe qué recibe); no lo persigas. Corrige el primero y vuelve a compilar.

### 3. Falta el `#include`

Si se borra la primera línea:

```
main.cpp:4:17: error: 'uikit' is not a namespace-name
main.cpp:9:5: error: 'App' was not declared in this scope
main.cpp:13:20: error: 'app' was not declared in this scope
```

Parece un montón de errores, pero la causa es una sola: sin el `#include`, el compilador no conoce nada de uikit. Cuando veas muchos errores de "no declarado" desde la primera línea, mira los `#include`.

### 4. Falta el punto y coma

```
main.cpp:20:21: error: expected ';' before '}' token
   20 |     return app.run()
      |                     ^
      |                     ;
```

El compilador hasta te enseña dónde falta (`;`). Ojo: a veces señala la línea **siguiente** a donde olvidaste el `;`.

### 5. Falta el enlazado

Si se borra la línea `target_link_libraries(...)`, el código compila pero no se puede enlazar:

```
/usr/bin/ld: CMakeFiles/hello.dir/main.cpp.o: in function `main':
main.cpp:(.text+0xa3): undefined reference to `uikit::App::App(std::__cxx11::basic_string<...
/usr/bin/ld: main.cpp:(.text+0x199): undefined reference to `uikit::App::createWindow(uikit::WindowOptions const&)'
```

"undefined reference to" = "el código usa esto pero no encuentro dónde está de verdad". Es un [error del enlazador](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABerror%20de%20enlazado%C2%BB%20en%20Linux%20cuando%20desarrollo%20programas%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20los%20comandos%20m%C3%A1s%20b%C3%A1sicos%20de%20ejemplo. "Explícamelo con la IA de Google (AI Mode)")<!--[[linker-error|error del enlazador]]-->, no del compilador: el programa que une las piezas no encontró la librería. Revisa `target_link_libraries`.

### 6. Se compila, pero la ventana no se abre

Si ejecutas el programa donde no hay pantalla (por ejemplo por SSH sin entorno gráfico) verás:

```
uikit: SDL video initialization failed: No available video device
```

No es un fallo del programa: no hay dónde dibujar. Ejecútalo desde tu sesión de escritorio. Más casos en [Preguntas frecuentes](../ayuda/preguntas-frecuentes.md).

## Probarlo sin abrir ventanas en tu escritorio

Todos los programas de estas páginas se comprueban automáticamente en una sesión de pruebas privada (una pantalla virtual, [Xvfb](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABXvfb%C2%BB%20en%20Linux%20cuando%20desarrollo%20programas%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20los%20comandos%20m%C3%A1s%20b%C3%A1sicos%20de%20ejemplo. "Explícamelo con la IA de Google (AI Mode)")<!--[[xvfb|Xvfb]]-->, con su propio [D-Bus](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABD-Bus%C2%BB%20en%20el%20escritorio%20de%20Linux%20y%20en%20las%20aplicaciones%20gr%C3%A1ficas%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20sin%20jerga. "Explícamelo con la IA de Google (AI Mode)")<!--[[dbus|D-Bus]]--> y una carpeta personal falsa) que guarda una [captura](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABcaptura%20de%20pantalla%C2%BB%20en%20Linux%20cuando%20desarrollo%20programas%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20los%20comandos%20m%C3%A1s%20b%C3%A1sicos%20de%20ejemplo. "Explícamelo con la IA de Google (AI Mode)")<!--[[screenshot|captura]]--> y se cierra. Lo hace `docs/tutorials/check.sh`, que también construye el proyecto exacto de esta página (el `CMakeLists.txt` de arriba es el archivo real de `docs/tutorials/first-app/`). Así, si algo de estas instrucciones dejara de funcionar, lo sabríamos.

## Lo que has aprendido

* Un programa se **compila**: de código a ejecutable; CMake dirige el proceso.
* `main.cpp` dice qué hace el programa; `CMakeLists.txt` dice cómo construirlo.
* Un programa uikit = una `App` + una ventana + un árbol de widgets + `app.run()`.
* Los errores se leen empezando por el primero, mirando archivo y línea.

Siguiente: [Tutorial 1, Hola mundo](../tutoriales/01-hola-mundo.md), donde cambiamos cosas de esta ventana.
