# Tutorial 4: Conversor de unidades

**Qué conseguirás:** una app donde escribes un número, eliges una conversión (km a millas, kg a libras, grados Celsius a
Fahrenheit) y ves el resultado al instante. Aprenderás a **leer lo que escribe el usuario sin que el programa se rompa**.

![El conversor: 10.00 km = 6.21 mi](../../images/tutorials/04-converter.png)

## 1. Objetivo

Un selector con tres opciones, una caja de texto con un número y una línea de resultado que se actualiza **mientras
escribes**.

## 2. Conceptos nuevos

* Un [control segmentado (SegmentedControl)](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABSegmentedControl%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[segmented-control|control segmentado (SegmentedControl)]]--> es una fila de opciones pegadas donde solo una está
  elegida (como las pestañas pequeñas de iOS o macOS).
* Un [texto (std::string)](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABcadena%20de%20texto%C2%BB%20en%20C%2B%2B%3F%20Expl%C3%ADcalo%20paso%20a%20paso%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20un%20ejemplo%20corto%20de%20c%C3%B3digo. "Explícamelo con la IA de Google (AI Mode)")<!--[[string|texto (std::string)]]--> es una cadena de letras. Lo que escribe el usuario siempre llega como **texto**, aunque sean
  cifras: `"12"` no es el número 12 hasta que lo conviertes.
* [Convertir texto en número](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20el%20parsing%20%28convertir%20un%20texto%20en%20un%20n%C3%BAmero%29%20en%20C%2B%2B%20y%20c%C3%B3mo%20comprobar%20errores%20cuando%20el%20texto%20no%20es%20v%C3%A1lido%2C%20con%20un%20ejemplo%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[parsing|Convertir texto en número]]--> (en inglés *parsing*) es esa conversión. Puede fallar: `"hola"` no es un número.
* Un [excepción](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20una%20excepci%C3%B3n%20en%20programaci%C3%B3n%20%28try%2Fcatch%29%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B%20y%20en%20Python. "Explícamelo con la IA de Google (AI Mode)")<!--[[exception|excepción]]--> es el aviso de error que lanza una función cuando no puede hacer su trabajo; con `try`/`catch` lo
  atrapamos en vez de dejar que el programa se caiga.
* `std::optional` es una caja que puede tener un valor **o estar vacía**. Es perfecta para "un número, o nada si el texto
  no valía".
* Un [test unitario](https://www.google.com/search?udm=50&q=Soy%20nuevo%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABtest%20unitario%C2%BB%3F%20Expl%C3%ADcalo%20con%20palabras%20sencillas%2C%20una%20analog%C3%ADa%20y%20un%20ejemplo%20corto. "Explícamelo con la IA de Google (AI Mode)")<!--[[unit-test|test unitario]]--> es un programa pequeño que comprueba que una función da las respuestas correctas.
* Un [switch](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20la%20instrucci%C3%B3n%20switch%2Fcase%20en%20C%2B%2B%2C%20con%20un%20ejemplo%20muy%20sencillo%20y%20cu%C3%A1ndo%20usarla%20en%20vez%20de%20if%2Felse. "Explícamelo con la IA de Google (AI Mode)")<!--[[switch-case|switch]]--> elige entre varios casos según un valor.

## 3. El código completo

El archivo está en [`docs/tutorials/code/04-converter.cpp`](../../tutorials/code/04-converter.cpp).

<!-- example: docs/tutorials/code/04-converter.cpp -->
```cpp
// Tutorial 4: Conversor de unidades. Leer un número y calcular.
#include <cstdio>
#include <optional>
#include <string>

#include <uikit/uikit.hpp>

using namespace uikit;

// --- Lógica pura: funciones normales, sin ventanas. Así se pueden probar solas. ---

// Convierte texto en número. Devuelve "nada" (nullopt) si el texto no es un número válido.
std::optional<double> parseNumber(const std::string& text) {
    try {
        std::size_t used = 0;
        double v = std::stod(text, &used);  // stod lanza una excepción si no hay número
        if (used != text.size()) return std::nullopt;  // sobraron letras: "12abc" no vale
        return v;
    } catch (...) {
        return std::nullopt;  // texto vacío o inválido
    }
}

// Cada conversión: índice 0 = km<->millas, 1 = kg<->libras, 2 = °C<->°F.
double convert(int kind, double value) {
    switch (kind) {
        case 0: return value * 0.621371;
        case 1: return value * 2.204623;
        default: return value * 9.0 / 5.0 + 32.0;
    }
}

const char* fromUnit(int kind) { return kind == 0 ? "km" : kind == 1 ? "kg" : "°C"; }
const char* toUnit(int kind) { return kind == 0 ? "mi" : kind == 1 ? "lb" : "°F"; }

// Prepara la frase que se enseña, o un aviso amable si el número no vale.
std::string describe(int kind, const std::string& text) {
    if (text.empty()) return "Type a number";
    auto v = parseNumber(text);
    if (!v) return "That is not a number";
    char buf[64];
    std::snprintf(buf, sizeof buf, "%.2f %s = %.2f %s", *v, fromUnit(kind), convert(kind, *v), toUnit(kind));
    return buf;
}

#ifndef CONVERTER_NO_MAIN  // (un test puede incluir este archivo sin la ventana)
int main() {
    App app("tutorial-converter", "es.example.TutorialConverter");
    auto& window = app.createWindow({.title = "Converter", .width = 380, .height = 240});

    int kind = 0;  // qué conversión está elegida
    auto input = TextField("Number").text("10");
    auto result = Label(describe(kind, "10")).font(TextStyle::Title2).verbatim();

    // Cuando cambia el número o la conversión, recalculamos y mostramos el resultado.
    auto update = [&kind, input, result]() mutable { result.setText(describe(kind, input.value())); };
    input.onChange([update](const std::string&) mutable { update(); });
    auto choice = SegmentedControl({"km - mi", "kg - lb", "C - F"}, 0).onChange([&kind, update](int i) mutable {
        kind = i;
        update();
    });

    window.setContent(VStack({choice, input, result}).spacing(14).padding(24));
    return app.run();
}
#endif
```

## 4. Qué hace, paso a paso

### Primero, la lógica sin ventanas

Fíjate en que **no** hay nada de uikit en las funciones `parseNumber`, `convert`, `describe`... Son funciones
normales que reciben datos y devuelven datos. Escribirlas así tiene una ventaja enorme: se pueden **probar solas**, sin
abrir ninguna ventana. Más abajo lo hacemos.

### `parseNumber`: leer sin romperse

```cpp
double v = std::stod(text, &used);
```

`std::stod` ("string to double") convierte texto en un número con [decimal](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABn%C3%BAmero%20decimal%C2%BB%20en%20programaci%C3%B3n%20con%20C%2B%2B%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[float|decimal]]-->es (`double`). Si el texto no empieza por un
número, lanza una excepción<!--[[exception|excepción]]-->; el `try { ... } catch (...) { return std::nullopt; }` la atrapa y devuelve
"nada". Además comprobamos `used != text.size()`: `stod` leería `"12abc"` como 12 e ignoraría `abc`; nosotros queremos
rechazarlo.

Quien llama a `parseNumber` recibe un `std::optional<double>`: o un número, o "vacío". Con `if (!v)` pregunta "¿vino
vacío?". Con `*v` saca el número de dentro. **Regla de oro:** el texto del usuario puede ser cualquier cosa; nunca
supongas que es válido.

### `convert` y las unidades

`convert(kind, value)` usa un `switch`: según `kind` (0, 1 o 2) multiplica por el factor de millas, libras o la fórmula
de Fahrenheit (`C * 9/5 + 32`). `fromUnit` y `toUnit` devuelven los nombres de las unidades.

### `describe`: la frase, con tacto

Si la caja está vacía dice "Type a number"; si no es un número dice "That is not a number" (en vez de cerrar la
app o mostrar `nan`); si todo va bien, formatea con `snprintf`: `%.2f` significa "número con 2 decimales".

### Conectar con la ventana

* `int kind = 0;` y `input` son el **estado**: la conversión elegida y el texto de la caja.
* `update` recalcula y escribe el resultado en el `Label`.
* `input.onChange(...)` llama a `update` cada vez que cambia el texto (letra a letra) y
  `SegmentedControl(...).onChange([&kind, update](int i) ...)` lo hace cuando eliges otra opción. `i` es la posición
  elegida (0, 1 o 2).

### Qué es `CONVERTER_NO_MAIN`

El `#ifndef ... #endif` alrededor de `main` hace que, si un archivo de test define antes `CONVERTER_NO_MAIN`, se salte la
parte de la ventana y solo se usen las funciones. Es un truco para poder probarlas. Para ti, en la app normal, no cambia nada.

**Una palabra que ya habrás visto:** `const` (en `const std::string& text`) es [constante](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABconst%C2%BB%20en%20C%2B%2B%3F%20Expl%C3%ADcalo%20paso%20a%20paso%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20un%20ejemplo%20corto%20de%20c%C3%B3digo. "Explícamelo con la IA de Google (AI Mode)")<!--[[const|constante]]-->: promete que la función no modificará ese dato. Sirve para evitar errores y para que C++ no copie el texto entero (la `&`).

## 5. Probar la lógica (test unitario)

En [`docs/tutorials/code/tests/04-converter-test.cpp`](../../tutorials/code/tests/04-converter-test.cpp) hay un programa
que incluye el tutorial sin ventana y comprueba los casos importantes: texto vacío, letras, `12abc`, decimales,
temperaturas y la frase final. `docs/tutorials/check.sh` lo compila y lo ejecuta; debe imprimir `converter logic ok`.
Cuando algún día cambies las fórmulas, ese test te avisará si rompes algo.

## 6. Compilar y ejecutar

`main.cpp` con el código y este `CMakeLists.txt`:

```cmake
cmake_minimum_required(VERSION 3.21)
project(conversor CXX)
find_package(uikit REQUIRED)
add_executable(conversor main.cpp)
target_link_libraries(conversor PRIVATE uikit::uikit)
```

```sh
cmake -S . -B build -G Ninja && cmake --build build && ./build/conversor
```

Desde el repositorio: `./build/tutorials/tutorial-04-converter` tras compilar `docs/tutorials` como en el tutorial 1.

## 7. Qué verás

El selector con "km - mi" marcado, la caja con `10` y debajo `10.00 km = 6.21 mi`. Escribe `100` y cambia a "C - F": `100.00 °C = 212.00 °F`. Escribe
`hola`: "That is not a number".

## 8. Prueba a cambiar...

1. Que rechace números negativos en km y kg: en `describe`, justo después de `if (!v) return "That is not a number";`
   añade `if (*v < 0 && kind != 2) return "Use a positive number";`.
2. Cambia el decimal `%.2f` por `%.0f` para quitar decimales.
3. Añade otra conversión: un `case 3` en `convert` (metros a pies: `value * 3.28084`), nombres en `fromUnit`/`toUnit`
   y una cuarta opción `"m - ft"` en el `SegmentedControl`. Piensa cómo añadir un caso al test.
4. Pon `.text("")` en el campo para que empiece vacío.

## 9. Si algo falla

* **`terminate called after throwing an instance of 'std::invalid_argument'` (el programa se cae)**: llamaste a `std::stod` o
  `std::stoi` sin `try/catch` con un texto inválido. Para eso existe `parseNumber`.
* **El resultado sale con coma o punto raro**: este conversor usa punto decimal (`12.5`), no coma. Prueba con `12.5`.
* **Error de `optional`**: no uses `*v` sin comprobar antes que hay valor.
* **El resultado no cambia al elegir otra opción**: ¿olvidaste llamar a `update()` en el callback del `SegmentedControl`?

## 10. Lo que has aprendido

* El texto del usuario hay que validarlo; `optional` y `try/catch` sirven para ello.
* Separar la lógica (funciones puras) de la ventana permite probarla sola.
* Cada evento (`onChange`) recalcula y actualiza: el mismo patrón del contador.

[Índice](../README.md) | Anterior: [Tutorial 3](03-lista-de-tareas.md) | Siguiente: [Tutorial 5: Ajustes](05-ajustes.md)
