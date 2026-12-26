# Tutorial 5: Una pantalla de ajustes

**Qué conseguirás:** una ventana de ajustes como la de cualquier sistema operativo, con interruptores, deslizadores y
casillas, que **recuerda lo que elegiste** aunque cierres la app y la vuelvas a abrir.

![La pantalla de ajustes con un interruptor de Wi-Fi, un deslizador de volumen y un selector de calidad](../../images/tutorials/05-settings.png)

## 1. Objetivo

Construiremos cuatro ajustes (Wi-Fi, volumen, calidad y actualizaciones automáticas), una línea de resumen que cambia
mientras tocas los controles y el truco que hace que todo se **guarde en un archivo**. Es el esqueleto de casi cualquier
app real.

## 2. Conceptos nuevos

* Un [formulario (Form)](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABForm%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[form|formulario (Form)]]--> es una tarjeta con filas ordenadas. Cada fila (FormRow<!--[[form|FormRow]]-->) lleva un título a la izquierda y
  un control a la derecha. Es el estilo de los "Ajustes del sistema".
* Un [interruptor (Toggle)](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABToggle%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[toggle|interruptor (Toggle)]]--> es un botón de dos estados: encendido o apagado, como un interruptor de luz.
* Un [deslizador (Slider)](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABSlider%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[slider|deslizador (Slider)]]--> te deja elegir un número arrastrando una bolita sobre una barra.
* Un [control segmentado](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABSegmentedControl%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[segmented-control|control segmentado]]--> es una fila de botones pegados de los que solo uno está elegido.
* Una [casilla (Checkbox)](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABCheckbox%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[checkbox|casilla (Checkbox)]]--> es un cuadradito que marcas o desmarcas.
* [Los ajustes](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABajustes%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[settings|Los ajustes]]--> son una libreta pequeña donde la app apunta cosas ("volumen = 0.8") para acordarse la próxima vez.
  Guardar algo para que sobreviva a cerrar el programa se llama **persistir** (hacer *persistente*). Sin esto, el programa
  olvida todo al cerrarse, igual que las variables: viven en la memoria, y la memoria se borra al terminar.
* Un [callback](https://www.google.com/search?udm=50&q=Soy%20nuevo%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABcallback%C2%BB%3F%20Expl%C3%ADcalo%20con%20palabras%20sencillas%2C%20una%20analog%C3%ADa%20y%20un%20ejemplo%20corto. "Explícamelo con la IA de Google (AI Mode)")<!--[[callback|callback]]--> y una [lambda](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABlambda%C2%BB%20en%20C%2B%2B%3F%20Expl%C3%ADcalo%20paso%20a%20paso%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20un%20ejemplo%20corto%20de%20c%C3%B3digo. "Explícamelo con la IA de Google (AI Mode)")<!--[[lambda|lambda]]--> los viste en el tutorial 2: una función que entregas para que se llame cuando algo ocurra. Aquí cada
  control tiene un `onChange` ("al cambiar") que recibe la lambda.
* Una [captura](https://www.google.com/search?udm=50&q=Quiero%20aprender%20C%2B%2B%20desde%20cero%3A%20expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABcaptura%C2%BB%2C%20para%20qu%C3%A9%20sirve%20y%20mu%C3%A9strame%20un%20ejemplo%20m%C3%ADnimo%20comentado%20l%C3%ADnea%20a%20l%C3%ADnea. "Explícamelo con la IA de Google (AI Mode)")<!--[[capture|captura]]--> `[&]` dice "la lambda puede usar y cambiar las variables de fuera". Es seguro aquí porque
  las variables viven en `main`, que no termina hasta que se cierra la app.

## 3. El código completo

El archivo está en [`docs/tutorials/code/05-settings.cpp`](../../tutorials/code/05-settings.cpp).

<!-- example: docs/tutorials/code/05-settings.cpp -->
```cpp
#include <uikit/uikit.hpp>  // todo uikit en un solo include
using namespace uikit;  // para escribir Form y no uikit::Form

int main() {
    App app("tutorial-settings", "es.example.TutorialSettings");  // el nombre decide dónde se guardan los ajustes
    auto& prefs = app.settings();  // la libreta de ajustes de esta app (un archivo en ~/.config/uikit/)

    // Leemos lo que se guardó la última vez. El segundo valor es el que se usa la primera vez.
    bool wifi = prefs.getBool("wifi", true);
    float volume = prefs.getFloat("volume", 0.5f);
    int quality = prefs.getInt("quality", 1);
    bool updates = prefs.getBool("updates", false);

    auto& window = app.createWindow({.title = "Settings", .width = 460, .height = 420});

    // Una etiqueta que resume el estado. verbatim() = "es un dato, no lo traduzcas".
    auto summary = Label("").secondary().verbatim();

    const char* qualityNames[] = {"Low", "Medium", "High"};  // los nombres de las tres calidades

    // Esta función reescribe el resumen con los valores de ahora mismo.
    auto showSummary = [&] {
        summary.node()->setText(std::string(wifi ? "Wi-Fi on" : "Wi-Fi off") + "  |  Volume " +
                                std::to_string(static_cast<int>(volume * 100)) + "%  |  Quality " +
                                qualityNames[quality] + "  |  Auto-updates " + (updates ? "on" : "off"));
    };
    showSummary();  // la primera vez que se dibuja ya muestra los valores guardados

    // Cada control avisa con onChange. Aquí hacemos tres cosas: guardar la variable, guardarla en el archivo, actualizar el resumen.
    auto wifiSwitch = Toggle("", wifi).onChange([&](bool on) {
        wifi = on;
        prefs.set("wifi", on);
        showSummary();
    });
    auto volumeSlider = Slider(volume, 0.0f, 1.0f).width(160).onChange([&](float v) {
        volume = v;
        prefs.set("volume", v);
        showSummary();
    });
    auto qualityPicker = SegmentedControl({"Low", "Medium", "High"}, quality).onChange([&](int index) {
        quality = index;
        prefs.set("quality", index);
        showSummary();
    });
    auto updatesBox = Checkbox("", updates).onChange([&](bool on) {
        updates = on;
        prefs.set("updates", on);
        showSummary();
    });

    // Un Form es una tarjeta con filas; cada FormRow lleva un título a la izquierda y el control a la derecha.
    window.setContent(VStack({Form({FormSection("Network", {FormRow("Wi-Fi", wifiSwitch)}),
                                    FormSection("Sound and picture",
                                                {FormRow("Volume", volumeSlider), FormRow("Quality", qualityPicker)}),
                                    FormSection({FormRow("Install updates automatically", updatesBox,
                                                         "Your choices are saved when you close the app")})}),
                              summary})
                          .spacing(16)
                          .padding(24));
    return app.run();  // a partir de aquí la app espera a que toques algo
}
```

## 4. Qué hace, paso a paso

1. **Crear la app y abrir la libreta.** `app.settings()` te da el objeto de ajustes. Detrás hay un archivo de texto en
   `~/.config/uikit/tutorial-settings/settings.conf` (el nombre sale del primer texto que le pasaste a `App`). Si no
   existe, se crea solo.
2. **Leer lo guardado.** `getBool("wifi", true)` significa: "dame el ajuste `wifi`; si todavía no existe, usa `true`". Hay
   `getBool`, `getInt`, `getFloat`, `getDouble` y `getString`. Por eso la primera vez que ejecutas la app ves los valores
   por defecto y las siguientes ves los tuyos.
3. **Una función de resumen.** `showSummary` es una lambda que reescribe el texto de la etiqueta con los valores de las
   variables. La llamamos una vez al principio y luego desde cada control.
4. **Cuatro controles, un patrón.** Cada `onChange` hace lo mismo en tres pasos: (a) actualiza la variable, (b) la guarda con
   `prefs.set("clave", valor)`, (c) llama a `showSummary()`. Cambiar el widget **no** cambia tu variable por arte de magia:
   tú decides qué pasa en el callback.
5. **El formulario.** `Form({...})` recibe secciones; cada `FormSection("Título", {filas})` agrupa filas. Una fila lleva
   título, el control y, si quieres, un subtítulo pequeño. Fíjate en que el mismo control se puede guardar en una variable
   (`wifiSwitch`) y colocar después donde convenga.
6. **Ejecutar.** `app.run()` espera a que toques cosas. Los ajustes se escriben poco después de cada cambio y al salir,
   así que no tienes que "guardar" nada a mano.

> **Analogía.** La app es una cocinera con mala memoria. La libreta de ajustes es su cuaderno de recetas favoritas:
> cada vez que cambias algo lo apunta, y al empezar el día lo primero que hace es leer el cuaderno.

## 5. Compilar y ejecutar

Desde la carpeta de tu proyecto (ver el [tutorial 1](01-hola-mundo.md) para crearla), con el código guardado como `main.cpp`:

```sh
cmake -S . -B build -G Ninja
cmake --build build
./build/mi-ajustes
```

Y el `CMakeLists.txt` mínimo es:

```cmake
cmake_minimum_required(VERSION 3.21)
project(mi-ajustes CXX)

find_package(uikit REQUIRED)
add_executable(mi-ajustes main.cpp)
target_link_libraries(mi-ajustes PRIVATE uikit::uikit)
```

Si prefieres compilar todos los tutoriales del repositorio de una vez: `docs/tutorials/check.sh` los construye y
comprueba que arrancan en una sesión gráfica privada.

## 6. Qué verás

Una tarjeta "Network" con el interruptor de Wi-Fi, otra "Sound and picture" con el volumen y la calidad, una tercera con
la casilla de actualizaciones y, debajo, el resumen en gris. Mueve el deslizador y el resumen cambia a la vez.

Cierra la app, vuelve a abrirla y verás tus valores. Aquí tienes la prueba real: en un entorno de pruebas movimos el
volumen a 80 % y la calidad a "High", cerramos, y la segunda ejecución arrancó así:

![La segunda ejecución muestra Volume 80% y Quality High](../../images/tutorials/05-settings-restored.png)

> Dato curioso: cuando una app se ejecuta solo para sacar una captura (`UIKIT_SCREENSHOT`), uikit **no** escribe los ajustes,
> para no ensuciar los tuyos. En uso normal sí se guardan.

## 7. Prueba a cambiar...

1. **Añadir un ajuste.** Debajo de la sección de actualizaciones añade
   `FormSection({FormRow("Notifications", Toggle("", prefs.getBool("notify", true)).onChange([&](bool on) { prefs.set("notify", on); }))})`.
   Es un ajuste nuevo que se guarda con la clave `notify`.
2. **Pasos del deslizador.** Cambia `Slider(volume, 0.0f, 1.0f).width(160)` por `Slider(volume, 0.0f, 1.0f).step(0.05f).width(160)`:
   el volumen saltará de 5 en 5 %.
3. **Un selector de idioma.** En la sección de sonido añade
   `FormRow("Language", Picker({"English", "Español"}, prefs.getInt("lang", 0)).onChange([&](int i) { prefs.set("lang", i); }))`.
   Un `Picker` es un menú desplegable.
4. **Empezar de cero.** Cambia el volumen por defecto (`0.5f`) a `0.8f` y vuelve a ejecutar: no cambia nada, porque ya hay un
   valor guardado y manda el guardado. Borra el archivo `~/.config/uikit/tutorial-settings/settings.conf` (con la app cerrada) y vuelve a abrirla.
5. **Abre el archivo.** Es texto plano: ábrelo con un editor y mira cómo se ve `volume = 0.8...`.

(Los cambios 1 a 3 los hemos compilado de verdad para asegurarnos de que funcionan.)

## 8. Si algo falla

* **"Cambio el volumen por defecto y no cambia."** Ya hay un valor guardado y manda el guardado. Borra `settings.conf` (ver arriba).
* **"No se guarda nada."** Mira que no estés ejecutando con `UIKIT_SCREENSHOT` puesto (modo captura, solo lectura) y que la app se
  cierre normalmente (no con `kill -9`), porque los cambios se escriben poco después de producirse y al salir.
* **Error `assignment of read-only variable 'wifi'`** (en español: "asignación de la variable de solo lectura"): escribiste
  `[=]` en vez de `[&]` en la captura. Con `[=]` la lambda trabaja con una **copia** de solo lectura; con `[&]` usa la
  variable original y puede cambiarla. (Verás además un segundo error sobre `Settings` "deleted function": es el mismo
  problema, intenta copiar la libreta de ajustes, que no se puede copiar.) Cuando hay muchos errores, lee **el primero**.
* **El resumen se ve cortado:** la ventana es estrecha. Aumenta `.width` en `createWindow`.
* **Una clave que ya existe en la app:** uikit guarda en el mismo archivo `appearance`, `accent` y `window.*`. No uses esos nombres.

## 9. Lo que has aprendido

* Un `Form` ordena controles en filas con título, y los controles tienen un `onChange`.
* Los ajustes se **leen** con `getXxx(clave, valorPorDefecto)` y se **guardan** con `set(clave, valor)`.
* Persistir es escribir en un archivo para que los datos sobrevivan a cerrar la app.
* Un mismo patrón sirve para todos los controles: variable, ajuste, resumen.

← [Tutorial 4](04-conversor-de-unidades.md) · [Índice](../README.md) · [Tutorial 6: un reproductor](06-reproductor.md) →
