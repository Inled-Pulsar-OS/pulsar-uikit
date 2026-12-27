# Tu primer programa en Rust

**Qué conseguirás:** una ventana de uikit hecha con [Rust](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20Rust%20desde%20cero.%20%C2%BFQu%C3%A9%20es%20%C2%ABRust%C2%BB%3F%20Expl%C3%ADcalo%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20un%20ejemplo%20corto%20comentado. "Explícamelo con la IA de Google (AI Mode)")<!--[[rust|Rust]]-->, un contador que funciona, y una idea clara de tres cosas que en Rust se ven distintas: los errores (`Result` y `?`), los *closures* y la propiedad (*ownership*) de los valores.

> Antes puede ayudarte leer [tu primer programa en Python](python.md): aquí se explica lo mismo (qué es un [binding](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABbinding%C2%BB%20en%20C%2B%2B%3F%20Expl%C3%ADcalo%20paso%20a%20paso%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20un%20ejemplo%20corto%20de%20c%C3%B3digo. "Explícamelo con la IA de Google (AI Mode)")<!--[[binding|binding]]-->, la librería `libuikit_c`), así que no lo repetimos entero. Solo necesitas saber qué es una variable y una función.

## 1. Cómo encaja Rust con uikit

Igual que en Python, Rust no habla C++ directamente: usa la [API de C](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABAPI%20de%20C%C2%BB%20en%20programaci%C3%B3n%20con%20C%2B%2B%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[c-api|API de C]]--> de `libuikit_c`. Hay dos [crates](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20Rust%20desde%20cero.%20%C2%BFQu%C3%A9%20es%20%C2%ABcrate%C2%BB%3F%20Expl%C3%ADcalo%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20un%20ejemplo%20corto%20comentado. "Explícamelo con la IA de Google (AI Mode)")<!--[[crate|crates]]--> (un *crate* es un paquete de Rust) en `bindings/rust`:

| Crate | Para qué sirve |
|---|---|
| `pulsar-uikit-sys` | Las funciones "en bruto" de C. Son `unsafe` (el compilador no puede comprobarlas). No lo uses salvo que quieras hacer tu propio envoltorio. |
| `pulsar-uikit` | **El que usas tú.** Envuelve lo anterior de forma segura: constructores encadenados, closures y errores con `Result`. |

Ninguno depende de nada más que de la librería estándar, así que compilan sin internet.

## 2. Lo que necesitas

1. **Rust y [cargo](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABcargo%C2%BB%20en%20el%20lenguaje%20Rust%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[cargo|cargo]]-->.** Cargo es la herramienta de Rust que crea proyectos, descarga dependencias, compila y ejecuta. Se instala con `rustup` (lo recomendado por el proyecto Rust, ver rustup.rs) o con el gestor de paquetes: en Arch, `sudo pacman -S rust`. Comprueba:

   ```sh
   cargo --version
   ```

2. **La librería `libuikit_c.so.1`** y el aviso de dónde está. Si instalaste `pulsar-uikit` y trae la API de C, Cargo la encuentra solo con [pkg-config](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20pkg-config%20en%20Linux%2C%20para%20qu%C3%A9%20sirve%20al%20compilar%20programas%20y%20c%C3%B3mo%20se%20usa%2C%20con%20un%20ejemplo%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[pkg-config|pkg-config]]--> (`pkg-config --libs uikit-c`). Si no (compruébalo con `pkg-config --modversion uikit-c`), compílala desde el código fuente como se explica en [la página de Python](python.md#2-lo-que-necesitas) y dile a Cargo dónde está:

   ```sh
   export UIKIT_C_LIB_DIR=$PWD/build/src/capi                       # para compilar (enlazar)
   export LD_LIBRARY_PATH=$PWD/build/src/capi:$PWD/build/src         # para ejecutar
   ```

   (Esto último solo hace falta con una librería sin instalar: es la misma idea que `UIKIT_C_LIBRARY` en Python.)

## 3. Crear tu proyecto desde cero

```sh
cargo new mi-app
cd mi-app
cargo add --path /ruta/a/pulsar-uikit/bindings/rust/pulsar-uikit
```

`cargo new` crea una carpeta con `Cargo.toml` (el "DNI" del proyecto: nombre y dependencias) y `src/main.rs`. `cargo add --path` escribe en `Cargo.toml` una línea como esta, que dice "mi programa usa el crate `pulsar-uikit` que está en esa carpeta":

```toml
[dependencies]
pulsar-uikit = { version = "0.5.4", path = "/ruta/a/pulsar-uikit/bindings/rust/pulsar-uikit" }
```

Pega el código de abajo en `src/main.rs` y ejecuta `cargo run`. Este camino lo hemos probado de principio a fin: crea el proyecto, añade la dependencia, compila y enlaza.

## 4. Hola mundo, línea a línea

El mismo programa está en el repositorio como `docs/tutorials/code/rust/src/bin/hello.rs` (un proyecto con varios programas; `cargo run --bin hello` elige uno).

<!-- example: docs/tutorials/code/rust/src/bin/hello.rs -->
```rust
// Hola mundo con Rust. Ejecútalo con:  cargo run --bin hello
use pulsar_uikit::*;  // trae App, Label, Button, VStack...

// Result<()> significa "o todo va bien, o te devuelvo un Error". El signo ? de abajo pasa el error hacia arriba.
fn main() -> Result<()> {
    let app = App::new("tutorial-rust-hello", Some("es.example.RustHello"))?;  // el programa entero
    let quit = app.handle();  // un "mando a distancia" de la app que el botón puede guardar
    let title = Label::new("Hello, world!")?.style(TextStyle::Title1);  // cada .método() ajusta el widget
    let button = Button::new("Quit")?.prominent().on_click(move || {
        // esto es un closure: una función sin nombre; "move" le da a ella el mando
        let _ = quit.quit(0);
    });
    let ui = VStack::new()?.spacing(12.0).padding(24.0).child(&title).child(&button);  // la columna
    let _window = app.window("Hello").size(360, 200).content(ui).build()?;  // la ventana; vive mientras exista _window
    std::process::exit(app.run());  // bucle de eventos hasta cerrar la ventana
}
```

![Ventana con el texto Hello, world! y un botón Quit](../../images/tutorials/rust-hello.png)

Tres ideas de Rust que aparecen:

**Errores como valores: `Result` y `?`.** En Rust no hay excepciones. Una función que puede fallar devuelve un [`Result`](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20Rust%20desde%20cero.%20%C2%BFQu%C3%A9%20es%20%C2%ABResult%C2%BB%3F%20Expl%C3%ADcalo%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20un%20ejemplo%20corto%20comentado. "Explícamelo con la IA de Google (AI Mode)")<!--[[result-type|`Result`]]-->: una caja que contiene el valor bueno (`Ok`) o un error (`Err`). El signo `?` detrás de una llamada significa "si salió bien, saca el valor; si salió mal, termina esta función y pasa el error hacia arriba". Así `main` devuelve `Result<()>` y, si algo falla (por ejemplo no hay pantalla), el programa se detiene con el mensaje del error.

**Los constructores encadenados (*builders*).** `Label::new("...")?.style(...)`: cada `.método()` ajusta algo y devuelve el widget para seguir encadenando. Es como pedir un café: "con leche, sin azúcar, grande". Los ajustes comunes (`padding`, `width`, `fill`...) valen para todos los widgets porque viven en un [trait](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20Rust%20desde%20cero.%20%C2%BFQu%C3%A9%20es%20%C2%ABtrait%C2%BB%3F%20Expl%C3%ADcalo%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20un%20ejemplo%20corto%20comentado. "Explícamelo con la IA de Google (AI Mode)")<!--[[trait|trait]]--> llamado `WidgetExt`: un *trait* es una lista de capacidades que un tipo promete tener.

**Los [closures](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABclausura%C2%BB%20en%20el%20lenguaje%20Rust%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[closure|closures]]-->.** `move || { ... }` es una función sin nombre que puede llevarse consigo valores de alrededor. Aquí el botón guarda un closure como su [callback](https://www.google.com/search?udm=50&q=Soy%20nuevo%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABcallback%C2%BB%3F%20Expl%C3%ADcalo%20con%20palabras%20sencillas%2C%20una%20analog%C3%ADa%20y%20un%20ejemplo%20corto. "Explícamelo con la IA de Google (AI Mode)")<!--[[callback|callback]]-->. La palabra `move` significa "este closure se queda con lo que usa".

## 5. Propiedad (*ownership*): por qué hay tantos `clone()`

En Rust, cada valor tiene **un dueño**, y cuando el dueño desaparece, el valor se limpia. Es la regla de la biblioteca: el libro es tuyo; si se lo regalas a un amigo, ya no lo tienes. Esto se llama [propiedad](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABpropiedad%C2%BB%20en%20el%20lenguaje%20Rust%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[ownership|propiedad]]-->, y es lo que permite a Rust no tener un recolector de basura ni errores de memoria.

Para un contador necesitamos que **varios** closures (uno por botón) compartan el mismo número. Rust lo exige explícito:

* `Rc<...>` ([Rc](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20son%20Rc%20y%20Cell%20en%20Rust%2C%20para%20qu%C3%A9%20sirven%20y%20cu%C3%A1ndo%20se%20usan%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[rc-cell|Rc]]-->) = un valor con varios dueños a la vez (cuenta cuántos hay y lo limpia cuando el último se va).
* `Cell<...>` = una caja donde se puede cambiar el número aunque el `Rc` esté compartido.
* `.clone()` en un `Rc` o en un widget no copia el dato: crea **otra mano que sujeta lo mismo**. Es barato. Por eso cada closure hace su `clone()` antes del `move`.

## 6. Un contador

<!-- example: docs/tutorials/code/rust/src/bin/counter.rs -->
```rust
// Un contador. Ejecútalo con:  cargo run --bin counter
use std::cell::Cell;
use std::rc::Rc;

use pulsar_uikit::*;

fn main() -> Result<()> {
    let app = App::new("tutorial-rust-counter", Some("es.example.RustCounter"))?;
    // El estado. Rc = varios dueños a la vez; Cell = se puede cambiar el número aunque lo compartan.
    let count = Rc::new(Cell::new(0i64));
    let label = Label::new("0")?.style(TextStyle::LargeTitle).verbatim();
    let plus = Button::new("Add")?.icon(Icon::Plus).prominent();
    let minus = Button::new("Subtract")?.icon(Icon::Minus);
    let reset = Button::new("Reset")?.tooltip("Back to zero").enabled(false);

    // "show" pone en pantalla el número. Cada closure se queda con su propia copia (clone) de lo que usa.
    let show = {
        let (count, label, reset) = (count.clone(), label.clone(), reset.clone());
        move || {
            let _ = label.set_text(&count.get().to_string());
            let _ = reset.set_enabled(count.get() != 0);
        }
    };
    // "change" fabrica un closure para cada botón: suma delta, o vuelve a cero si delta es 0.
    let change = |delta: i64| {
        let (count, show) = (count.clone(), show.clone());
        move || {
            count.set(if delta == 0 { 0 } else { count.get() + delta });
            show();
        }
    };
    let plus = plus.on_click(change(1));
    let minus = minus.on_click(change(-1));
    let reset = reset.on_click(change(0));

    let ui = VStack::new()?
        .spacing(16.0)
        .padding(24.0)
        .align(HAlign::Center, VAlign::Center)
        .child(&label)
        .child(HStack::new()?.spacing(8.0).child(&minus).child(&plus))
        .child(&reset);
    let _window = app.window("Counter").size(320, 220).content(ui).build()?;
    std::process::exit(app.run());
}
```

![Contador con los botones Subtract y Add](../../images/tutorials/rust-counter.png)

Para ejecutarlo desde el repositorio:

```sh
cd docs/tutorials/code/rust
cargo run --bin counter
```

Los widgets de este crate no se pueden mover a otro hilo (el compilador lo impide: son `!Send`). Es una protección: la interfaz solo se toca desde el hilo principal. Para pedir algo desde otro hilo existe `post()`, que sí lo permite.

## 7. Comparación: el mismo contador en tres lenguajes

| | C++ | Python | Rust |
|---|---|---|---|
| Cómo se arranca | se compila y se ejecuta el binario | `python3 contador.py` | `cargo run` |
| Crear la ventana | `app.createWindow({...})` | `with app.window("Counter", 320, 220):` | `app.window("Counter").size(320, 220)...build()?` |
| Colocar hijos | `VStack({a, b})` | `with VStack(): a; b` | `VStack::new()?.child(&a).child(&b)` |
| Respuesta a un clic | `.onClick([&]{ ... })` | `@boton.on_click` | `.on_click(move \|\| { ... })` |
| El estado | variable capturada | variable + `nonlocal` | `Rc<Cell<i64>>` |
| Errores | excepciones / fallos | excepciones de Python | `Result` y `?` |

## 8. Prueba a cambiar...

1. En `hello.rs` cambia `TextStyle::Title1` por `TextStyle::LargeTitle`.
2. En `counter.rs` cambia `change(1)` por `change(5)`: **Add** suma de cinco en cinco.
3. En `counter.rs` quita `.prominent()` del botón **Add**.
4. En `hello.rs` cambia `.size(360, 200)` por `.size(600, 300)`.

## 9. Si algo falla

* **`warning: pulsar-uikit-sys@0.5.4: pkg-config could not find uikit-c; linking -luikit_c from the default paths. Install the pulsar-uikit package, or set UIKIT_C_LIB_DIR / PKG_CONFIG_PATH.`**, seguido de **`ld.lld: error: unable to find library -luikit_c`**: el compilador no encuentra la librería. Instala el paquete o exporta `UIKIT_C_LIB_DIR` como en el apartado 2.
* **`error while loading shared libraries: libuikit_c.so.1: cannot open shared object file`** al *ejecutar*: compiló bien, pero al arrancar no sabe dónde está la librería. Exporta `LD_LIBRARY_PATH` (solo si usas una copia sin instalar).
* **`error[E0599]: no method named 'handle' found for enum 'std::result::Result<T, E>'`**: te has dejado el `?` tras `App::new(...)`. Sin él tienes la caja `Result`, no la app. Pon el `?`.
* **No hay pantalla** (SSH, contenedor): el programa termina con un error de tipo `NoDisplay`. Ejecútalo en el escritorio; para pruebas existe `tests/isolated-session.sh`, que usa un servidor gráfico virtual ([Xvfb](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABXvfb%C2%BB%20en%20Linux%20cuando%20desarrollo%20programas%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20los%20comandos%20m%C3%A1s%20b%C3%A1sicos%20de%20ejemplo. "Explícamelo con la IA de Google (AI Mode)")<!--[[xvfb|Xvfb]]-->).

## 10. Lo que has aprendido

Un crate seguro envuelve la librería; `?` propaga errores; los closures son callbacks<!--[[callback|callbacks]]--> que se llevan sus datos; `Rc` y `clone()` comparten propiedad; y el compilador te protege.

Referencia completa (inglés): [bindings/rust.md](../../bindings/rust.md). **Siguiente:** [preguntas frecuentes](../ayuda/preguntas-frecuentes.md).
