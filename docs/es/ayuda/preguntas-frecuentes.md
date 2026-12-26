# Preguntas frecuentes y errores comunes

**Lo que te llevas de esta página:** respuestas rápidas a los tropiezos más habituales, y a dónde acudir si no encuentras la tuya.

[Índice](../README.md)

Los fragmentos de código de esta página son trozos sueltos para ilustrar, no programas completos. Los programas completos (que sí se compilan y ejecutan en cada comprobación) están en los [tutoriales](../tutoriales/01-hola-mundo.md).

## Instalar y compilar

### CMake dice que no encuentra uikit (`Could not find a package configuration file provided by "uikit"`)

El [paquete de CMake](https://www.google.com/search?udm=50&q=Soy%20principiante%20y%20uso%20Linux%20%28Arch%20o%20Debian%29.%20Expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABfind_package%C2%BB%2C%20para%20qu%C3%A9%20sirve%20al%20programar%20y%20c%C3%B3mo%20se%20usa%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[find-package|paquete de CMake]]--> de uikit no está donde CMake mira. Comprueba que existe `/usr/lib/cmake/uikit` (instalación de paquete). Si lo instalaste en una carpeta propia, pásale la ruta: `cmake -S . -B build -DCMAKE_PREFIX_PATH=$HOME/uikit-local`. Mensaje completo comentado en [Tu primera app](../empieza/primera-app.md#1-cmake-no-encuentra-uikit).

### `undefined reference to uikit::...` al final de la compilación

Es un [error del enlazador](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABerror%20de%20enlazado%C2%BB%20en%20Linux%20cuando%20desarrollo%20programas%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20los%20comandos%20m%C3%A1s%20b%C3%A1sicos%20de%20ejemplo. "Explícamelo con la IA de Google (AI Mode)")<!--[[linker-error|error del enlazador]]-->: falta unir tu programa con la librería. Añade `target_link_libraries(tu_programa PRIVATE uikit::uikit)` al `CMakeLists.txt`. Si el error menciona `MediaPlayer`, `AudioOutput` o vídeo, te falta además la librería de medios: `target_link_libraries(tu_programa PRIVATE uikit::uikit uikit::media)` (ver [Media](../../media.md)).

### Cambié algo en `CMakeLists.txt` y no se nota

Vuelve a ejecutar la configuración (`cmake -S . -B build -G Ninja`) y luego `cmake --build build`. Si algo quedó raro, borra la carpeta `build` y empieza de cero: es seguro, se puede regenerar.

### `fatal error: uikit/uikit.hpp: No such file or directory`

El compilador no encuentra las cabeceras. Con CMake y `target_link_libraries(... uikit::uikit)` se arregla solo; si compilas a mano con `g++`, tendrás que indicar `-I` con la carpeta de las cabeceras.

## Ejecutar

### No se abre ninguna ventana / `SDL video initialization failed`

Un programa gráfico necesita una pantalla donde dibujar. Si estás por SSH, en un contenedor o en una máquina virtual sin entorno gráfico no hay ninguna. Ejecútalo en una sesión de escritorio. Para probar sin abrir ventanas de verdad (pruebas, capturas, integración continua) está el modo de [captura](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABcaptura%20de%20pantalla%C2%BB%20en%20Linux%20cuando%20desarrollo%20programas%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20los%20comandos%20m%C3%A1s%20b%C3%A1sicos%20de%20ejemplo. "Explícamelo con la IA de Google (AI Mode)")<!--[[screenshot|captura]]--> dentro de un servidor gráfico virtual ([Xvfb](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABXvfb%C2%BB%20en%20Linux%20cuando%20desarrollo%20programas%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20los%20comandos%20m%C3%A1s%20b%C3%A1sicos%20de%20ejemplo. "Explícamelo con la IA de Google (AI Mode)")<!--[[xvfb|Xvfb]]-->); mira `docs/tutorials/check.sh` como ejemplo completo.

### ¿Wayland o X11? Quiero elegir

uikit usa SDL3, que elige solo. Para forzarlo: `SDL_VIDEO_DRIVER=wayland ./mi_app` o `SDL_VIDEO_DRIVER=x11 ./mi_app`. [Wayland](https://www.google.com/search?udm=50&q=No%20soy%20experto%3A%20%C2%BFqu%C3%A9%20es%20%C2%ABWayland%C2%BB%20en%20el%20mundo%20de%20las%20aplicaciones%20de%20escritorio%20y%20los%20gr%C3%A1ficos%3F%20Cu%C3%A9ntamelo%20con%20una%20analog%C3%ADa%20sencilla. "Explícamelo con la IA de Google (AI Mode)")<!--[[wayland|Wayland]]--> y [X11](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABX11%C2%BB%20en%20el%20escritorio%20de%20Linux%20y%20en%20las%20aplicaciones%20gr%C3%A1ficas%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20sin%20jerga. "Explícamelo con la IA de Google (AI Mode)")<!--[[x11|X11]]--> son los dos sistemas que usa Linux para mostrar ventanas. Una [variable de entorno](https://www.google.com/search?udm=50&q=Soy%20principiante%20y%20uso%20Linux%20%28Arch%20o%20Debian%29.%20Expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABvariable%20de%20entorno%C2%BB%2C%20para%20qu%C3%A9%20sirve%20al%20programar%20y%20c%C3%B3mo%20se%20usa%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[environment-variable|variable de entorno]]--> puesta delante de la orden vale solo para esa ejecución. Todas las que lee uikit están en [Variables de entorno](../../environment.md).

### En una máquina virtual o sin GPU el cristal se ve borroso, lento o sin efecto

Sin tarjeta gráfica, el dibujo lo hace el procesador ("renderizado por software") y los efectos de [cristal](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABLiquid%20Glass%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[liquid-glass|cristal]]--> y [desenfoque](https://www.google.com/search?udm=50&q=No%20soy%20experto%3A%20%C2%BFqu%C3%A9%20es%20%C2%ABdesenfoque%C2%BB%20en%20el%20mundo%20de%20las%20aplicaciones%20de%20escritorio%20y%20los%20gr%C3%A1ficos%3F%20Cu%C3%A9ntamelo%20con%20una%20analog%C3%ADa%20sencilla. "Explícamelo con la IA de Google (AI Mode)")<!--[[blur|desenfoque]]--> cuestan mucho. Puedes pedir un aspecto plano: `UIKIT_LIQUID_GLASS=off` o `UIKIT_NO_TRANSPARENCY=1`. Para forzar el [renderizador](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABrenderizador%C2%BB%20en%20el%20escritorio%20de%20Linux%20y%20en%20las%20aplicaciones%20gr%C3%A1ficas%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20sin%20jerga. "Explícamelo con la IA de Google (AI Mode)")<!--[[renderer|renderizador]]--> [OpenGL](https://www.google.com/search?udm=50&q=No%20soy%20experto%3A%20%C2%BFqu%C3%A9%20es%20%C2%ABOpenGL%C2%BB%20en%20el%20mundo%20de%20las%20aplicaciones%20de%20escritorio%20y%20los%20gr%C3%A1ficos%3F%20Cu%C3%A9ntamelo%20con%20una%20analog%C3%ADa%20sencilla. "Explícamelo con la IA de Google (AI Mode)")<!--[[opengl|OpenGL]]-->: `UIKIT_RENDERER=opengl`. Todo esto es solo para ese arranque; tu app no necesita cambiar.

### Mi app va "a trompicones" con los efectos elásticos

El efecto [jelly](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABjelly%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[jelly|jelly]]--> se puede apagar con `UIKIT_JELLY=off` o `.jelly(false)` en una pieza. Y respeta el ajuste del escritorio "reducir movimiento": [Jelly](../conceptos/07-jelly.md).

## Código

### Cambié el texto y la ventana no se actualiza (o cambia otro)

Cuando escribes `Label("Hola")` directamente dentro de `setContent(...)`, la ventana guarda el widget pero tú no te quedas con ninguna forma de tocarlo después. Para cambiarlo necesitas guardar su [asa](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABasa%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[handle|asa]]--> (handle) en una variable y llamar a `setText` sobre ella:

```cpp
auto titulo = Label("Hola");        // guarda el handle
window.setContent(VStack({titulo}));
titulo.setText("Adiós");            // más tarde, dentro de un callback
```

### Mi programa se cierra de golpe al pulsar un botón (¡[segfault](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABfallo%20de%20segmentaci%C3%B3n%C2%BB%20en%20programaci%C3%B3n%20con%20C%2B%2B%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[segfault|segfault]]-->!)

Casi siempre es una **captura por referencia que ya no existe**. Un [lambda](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABlambda%C2%BB%20en%20C%2B%2B%3F%20Expl%C3%ADcalo%20paso%20a%20paso%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20un%20ejemplo%20corto%20de%20c%C3%B3digo. "Explícamelo con la IA de Google (AI Mode)")<!--[[lambda|lambda]]--> puede "capturar" variables de fuera: `[&]` las captura por [referencia](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABreferencia%C2%BB%20en%20programaci%C3%B3n%20con%20C%2B%2B%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[reference|referencia]]--> (el original), `[=]` por copia. Si la variable original desaparece antes de que se llame al [callback](https://www.google.com/search?udm=50&q=Soy%20nuevo%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABcallback%C2%BB%3F%20Expl%C3%ADcalo%20con%20palabras%20sencillas%2C%20una%20analog%C3%ADa%20y%20un%20ejemplo%20corto. "Explícamelo con la IA de Google (AI Mode)")<!--[[callback|callback]]-->, la referencia apunta a la nada:

```cpp
void montar(Window& w) {
    int contador = 0;                               // vive solo mientras dura montar()
    auto b = Button("+1").onClick([&] { ++contador; });   // MAL: [&] guarda una referencia a 'contador'
    w.setContent(b);
}                                                   // contador desaparece aquí; el clic ocurrirá después
```

Soluciones: declara la variable donde viva tanto como la app (en `main`, antes de `app.run()`), o usa una copia de un `std::shared_ptr` (el dueño compartido: la variable vive mientras algún callback la tenga). Los widgets, en cambio, sí se capturan por copia sin problema: `[label]`. Más en [Estado y eventos](../conceptos/03-estado-y-eventos.md).

### Mi app se cuelga o falla cuando uso un [hilo](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABhilo%C2%BB%20en%20inform%C3%A1tica%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[thread|hilo]]-->

Todo lo de uikit tiene que ocurrir en el [hilo de la interfaz](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABhilo%20de%20la%20interfaz%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[ui-thread|hilo de la interfaz]]-->. Desde otro hilo, lo único seguro es [App::post](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABpost%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[post|App::post]]-->, que pide al hilo de la interfaz que ejecute tu función:

```cpp
std::thread([&app, etiqueta] {
    std::string resultado = calculoLento();                       // en el hilo auxiliar
    app.post([etiqueta, resultado] { etiqueta.setText(resultado); });  // de vuelta en el de la interfaz
}).detach();
```

Explicado paso a paso en [El hilo de la interfaz](../conceptos/04-hilo-de-la-interfaz.md).

### Un texto largo no se parte en varias líneas (o se sale de la ventana)

El texto se parte al ancho que le ofrece su contenedor. Dentro de una pila hace falta darle un ancho: `.fillWidth()` o `.width(300)`. Para limitar las líneas: `.lineLimit(2)`. Ver [Layout](../conceptos/02-layout.md).

### Mi texto no se traduce (o se traduce cuando no debe)

Los textos literales (`Label("Save")`) se buscan en los [catálogos](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABcat%C3%A1logo%20de%20traducciones%C2%BB%20en%20Linux%20cuando%20desarrollo%20programas%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20los%20comandos%20m%C3%A1s%20b%C3%A1sicos%20de%20ejemplo. "Explícamelo con la IA de Google (AI Mode)")<!--[[catalogue|catálogos]]--> de traducción. Si es un dato (un nombre de archivo, un número, lo que escribió el usuario) marca `.verbatim()` para que no se traduzca nunca. Para probar un idioma sin cambiar el sistema: `UIKIT_LANGUAGE=es ./mi_app`. Ver [Traducciones](../conceptos/09-traducciones.md).

### El programa compila pero la ventana sale vacía o con un tamaño raro

Mira que llamaste a `window.setContent(...)` y que el tamaño de `createWindow` está en **puntos** (no píxeles; en una pantalla de alta densidad el programa los escala solo).

## Dónde pedir ayuda

Esto es lo que hay de verdad, sin inventar nada:

* **Esta documentación**: el [glosario](../glosario.md) para las palabras raras, los [tutoriales](../tutoriales/01-hola-mundo.md) y la [referencia](../../README.md).
* **Los ejemplos**: `docs/examples/` y `docs/tutorials/code/` son programas completos que funcionan.
* **El repositorio del proyecto en GitHub**, `Inled-Pulsar-OS/pulsar-uikit`: ahí se abren las *issues* ([incidencias](https://www.google.com/search?udm=50&q=Soy%20nuevo%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABissue%C2%BB%3F%20Expl%C3%ADcalo%20con%20palabras%20sencillas%2C%20una%20analog%C3%ADa%20y%20un%20ejemplo%20corto. "Explícamelo con la IA de Google (AI Mode)")<!--[[issue|incidencias]]-->: avisos de fallos o peticiones). Hoy es un repositorio **privado**, así que solo lo ve quien tiene acceso.
* **Contacto de los mantenedores**: el paquete `pulsar-uikit` lo mantiene Jaime, `info@inled.es` (aparece en el campo `Maintainer` del archivo `DEBIAN/control`), y el proyecto vive en `inled.es`.

No hemos encontrado en el repositorio ningún foro, chat ni lista de correo, así que no te mandamos a ninguno. Si pides ayuda, ayuda a quien te responda: cuenta qué quieres lograr, copia el mensaje de error **completo** y el trozo de código mínimo que lo provoca, y di tu sistema (Pulsar OS, Arch, Debian...) y la versión de uikit (`pacman -Q pulsar-uikit`).
