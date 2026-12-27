# Tu primer programa en Python

**Qué conseguirás:** una ventana de uikit hecha con Python en unas 15 líneas, entender cada línea, y luego un contador y una lista de tareas. No hace falta saber C++.

> Si todavía no has leído nada de uikit, mira primero [qué es uikit](../empieza/que-es-uikit.md). Aquí solo hace falta saber lo básico de [Python](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABPython%C2%BB%20en%20Python%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[python|Python]]-->: variables, funciones y `if`.

## 1. Qué es un "binding" y por qué existe

uikit está escrito en C++. Eso no impide usarlo desde otros lenguajes: existe un **[binding (puente)](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABbinding%C2%BB%20en%20C%2B%2B%3F%20Expl%C3%ADcalo%20paso%20a%20paso%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20un%20ejemplo%20corto%20de%20c%C3%B3digo. "Explícamelo con la IA de Google (AI Mode)")<!--[[binding|binding (puente)]]-->**, que es un trozo de código que permite a un lenguaje hablar con una librería escrita en otro. Imagina un traductor sentado entre dos personas: tú hablas Python, uikit habla C++, el traductor pasa los mensajes.

El traductor tiene dos mitades:

```
 tu programa Python  ->  pulsar_uikit (módulo Python)  ->  libuikit_c.so.1  ->  libuikit.so (C++)
                         usa [[ctypes]] para llamar          la [[c-api|API de C]], un idioma
                                                              sencillo que todos entienden
```

* `libuikit_c.so.1` es una [librería compartida](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABlibrer%C3%ADa%20compartida%C2%BB%20en%20Linux%20cuando%20desarrollo%20programas%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20los%20comandos%20m%C3%A1s%20b%C3%A1sicos%20de%20ejemplo. "Explícamelo con la IA de Google (AI Mode)")<!--[[shared-library|librería compartida]]--> que ya viene con el paquete `pulsar-uikit`. Expone la [API de C](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABAPI%20de%20C%C2%BB%20en%20programaci%C3%B3n%20con%20C%2B%2B%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[c-api|API de C]]-->: funciones simples como "crea un botón" o "cambia el texto de esta etiqueta".
* `pulsar_uikit` es un [módulo](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20un%20m%C3%B3dulo%20en%20Python%20y%20c%C3%B3mo%20se%20importa%20con%20import%2C%20con%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[module|módulo]]--> de Python que usa **[ctypes](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20Python%20desde%20cero.%20%C2%BFQu%C3%A9%20es%20%C2%ABctypes%C2%BB%20y%20para%20qu%C3%A9%20sirve%3F%20Expl%C3%ADcalo%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20corto%20comentado. "Explícamelo con la IA de Google (AI Mode)")<!--[[ctypes|ctypes]]-->** (viene con Python, no hay que instalarlo) para llamar a esas funciones, y las presenta de forma "pythónica": clases, bloques `with` y decoradores.

No hay nada que compilar para usar el módulo: es Python puro.

## 2. Lo que necesitas

1. **Python 3.9 o más nuevo.** Compruébalo en una [terminal](https://www.google.com/search?udm=50&q=Soy%20principiante%20y%20uso%20Linux%20%28Arch%20o%20Debian%29.%20Expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABterminal%C2%BB%2C%20para%20qu%C3%A9%20sirve%20al%20programar%20y%20c%C3%B3mo%20se%20usa%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[terminal|terminal]]-->:

   ```sh
   python3 --version
   ```

2. **La librería `libuikit_c.so.1`.** Comprueba si la tienes:

   ```sh
   ls /usr/lib/libuikit_c.so.1
   ```

   Si el comando te dice "No existe el fichero", tu `pulsar-uikit` instalado es anterior a la API de C. Compílala desde el código fuente (en la carpeta del repositorio `pulsar-uikit`; las dependencias están en la [guía de instalación](../empieza/instalar.md)):

   ```sh
   cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DUIKIT_BUILD_TESTS=OFF -DUIKIT_BUILD_APPS=OFF
   cmake --build build
   ```

   La librería queda en `build/src/capi/libuikit_c.so.1`. Dile a Python dónde está con una [variable de entorno](https://www.google.com/search?udm=50&q=Soy%20principiante%20y%20uso%20Linux%20%28Arch%20o%20Debian%29.%20Expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABvariable%20de%20entorno%C2%BB%2C%20para%20qu%C3%A9%20sirve%20al%20programar%20y%20c%C3%B3mo%20se%20usa%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[environment-variable|variable de entorno]]-->:

   ```sh
   export UIKIT_C_LIBRARY=$PWD/build/src/capi/libuikit_c.so.1
   export LD_LIBRARY_PATH=$PWD/build/src/capi:$PWD/build/src
   ```

3. **El módulo `pulsar_uikit`.** Aún no está en las distribuciones, así que tienes dos opciones:

   * **Usarlo desde el código fuente** (lo más simple). Desde la raíz del repositorio:

     ```sh
     PYTHONPATH=bindings/python python3 tu_programa.py
     ```

     `PYTHONPATH` es una lista de carpetas extra donde Python busca módulos.
   * **Instalarlo en un [entorno virtual](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20Python%20desde%20cero.%20%C2%BFQu%C3%A9%20es%20%C2%ABentorno%20virtual%C2%BB%20y%20para%20qu%C3%A9%20sirve%3F%20Expl%C3%ADcalo%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20corto%20comentado. "Explícamelo con la IA de Google (AI Mode)")<!--[[virtual-environment|entorno virtual]]-->**: una carpeta aparte con su propia copia de Python y sus paquetes, para no ensuciar el sistema. Con [pip](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABpip%C2%BB%20en%20Python%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[pip|pip]]-->:

     ```sh
     python3 -m venv --system-site-packages mi-entorno
     mi-entorno/bin/pip install --no-build-isolation --no-deps bindings/python
     mi-entorno/bin/python tu_programa.py
     ```

     (`--system-site-packages` y `--no-build-isolation` hacen que `pip` use el `setuptools` del sistema y no necesite internet; si tienes red, `python3 -m venv mi-entorno` y `pip install bindings/python` también valen.) Esta combinación está comprobada: `import pulsar_uikit` funciona dentro del entorno.

Para comprobar que todo está en su sitio:

```sh
PYTHONPATH=bindings/python python3 -c "import pulsar_uikit; print(pulsar_uikit.library_version())"
```

Debe imprimir un número de versión (por ejemplo `0.5.5`).

## 3. Hola mundo, línea a línea

<!-- example: docs/tutorials/code/python/hello.py -->
```python
# Hola mundo con Python. Ejecútalo con:  python3 hello.py
from pulsar_uikit import App, Button, Label, TextStyle, VStack  # traemos las piezas que usamos


def main() -> int:
    # App es el programa entero. "with" garantiza que se limpia al terminar.
    with App("tutorial-python-hello", "es.example.PythonHello") as app:
        # Una ventana de 360 x 200 puntos. Lo que creemos dentro del "with" va dentro de ella.
        with app.window("Hello", 360, 200):
            with VStack(spacing=12, padding=24):  # columna vertical
                Label("Hello, world!", style=TextStyle.TITLE1)  # el texto grande
                Button("Quit", prominent=True, on_click=app.quit)  # al pulsarlo, cierra la app
        return app.run()  # arranca el bucle de eventos hasta cerrar la ventana


if __name__ == "__main__":  # solo si lanzamos este archivo directamente
    raise SystemExit(main())
```

Para ejecutarlo (desde la raíz del repositorio, con la librería accesible como en el apartado anterior):

```sh
PYTHONPATH=bindings/python python3 docs/tutorials/code/python/hello.py
```

Verás una ventana así (oscura o clara, según tu escritorio):

![Ventana con el texto Hello, world! y un botón Quit](../../images/tutorials/python-hello.png)

Dos ideas de Python que aparecen aquí y que quizá no conozcas:

**El bloque `with` ([gestor de contexto](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20el%20bloque%20with%20%28gestor%20de%20contexto%29%20en%20Python%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[context-manager|gestor de contexto]]-->).** `with algo:`<!--[[context-manager|`with algo:`]]--> significa "prepara `algo`, ejecuta lo que hay indentado debajo y, pase lo que pase, límpialo al final". Como cuando entras a una sala: abres la puerta al entrar y la cierras al salir. En uikit lo usamos de dos maneras: `with App(...)` para que la aplicación se cierre bien, y `with VStack(...)` para decir "todo lo que crees aquí dentro va dentro de esta columna". Por eso no hay que escribir `columna.add(etiqueta)`: basta con crear la etiqueta dentro del `with`.

**Los argumentos con nombre.** `Label("Hello", style=TextStyle.TITLE1)`: `style=` es un argumento con nombre. Los ajustes de aspecto (`padding=24`, `spacing=12`, `fill="x"`, `tooltip="..."`) se pasan así.

Y una idea de uikit: el [bucle de eventos](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABbucle%20de%20eventos%C2%BB%20en%20inform%C3%A1tica%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[event-loop|bucle de eventos]]--> (`app.run()`) es un `while` infinito oculto que espera a que ocurra algo (un clic, una tecla) y avisa a tu código. Solo termina cuando se cierra la última ventana.

## 4. Un contador: variables, clics y decoradores

Un programa interesante hace cosas cuando tocas algo. Aquí tenemos una [variable](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABvariable%C2%BB%20en%20C%2B%2B%3F%20Expl%C3%ADcalo%20paso%20a%20paso%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20un%20ejemplo%20corto%20de%20c%C3%B3digo. "Explícamelo con la IA de Google (AI Mode)")<!--[[variable|variable]]--> (`count`) que es el **[estado](https://www.google.com/search?udm=50&q=Soy%20nuevo%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABestado%C2%BB%3F%20Expl%C3%ADcalo%20con%20palabras%20sencillas%2C%20una%20analog%C3%ADa%20y%20un%20ejemplo%20corto. "Explícamelo con la IA de Google (AI Mode)")<!--[[state|estado]]-->** del programa: lo que recuerda. Cada botón tiene una función que cambia ese estado y refresca lo que se ve.

<!-- example: docs/tutorials/code/python/counter.py -->
```python
# Un contador: un botón cambia una variable y actualizamos el texto. Ejecútalo con:  python3 counter.py
from pulsar_uikit import App, Button, HStack, Icon, Label, TextStyle, VStack


def main() -> int:
    count = 0  # el ESTADO: el número que mostramos
    with App("tutorial-python-counter", "es.example.PythonCounter") as app:
        with app.window("Counter", 320, 220):
            with VStack(spacing=16, padding=24, align=("center", "center")):
                label = Label("0", style=TextStyle.LARGE_TITLE, verbatim=True)  # verbatim: es un dato, no se traduce
                with HStack(spacing=8):
                    minus = Button("Subtract", icon=Icon.MINUS)
                    plus = Button("Add", icon=Icon.PLUS, prominent=True)
                reset = Button("Reset", tooltip="Back to zero", enabled=False)  # empieza desactivado

        def show() -> None:
            # Pone en pantalla lo que dice la variable.
            label.text = str(count)
            reset.enabled = count != 0

        @plus.on_click  # "decorador": registra la función de abajo como respuesta al clic
        def _add() -> None:
            nonlocal count  # queremos cambiar la variable de fuera, no crear otra
            count += 1
            show()

        @minus.on_click
        def _subtract() -> None:
            nonlocal count
            count -= 1
            show()

        @reset.on_click
        def _reset() -> None:
            nonlocal count
            count = 0
            show()

        show()
        return app.run()


if __name__ == "__main__":
    raise SystemExit(main())
```

![Contador con los botones Subtract y Add](../../images/tutorials/python-counter.png)

Los **[decoradores](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20un%20decorador%20%28%40%29%20en%20Python%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo%20con%20un%20bot%C3%B3n. "Explícamelo con la IA de Google (AI Mode)")<!--[[decorator|decoradores]]-->** son esas líneas con `@`. Escribir

```python
@plus.on_click
def _add():
    ...
```

es lo mismo que escribir la función y después decir `plus.on_click(_add)`: "cuando pulsen este botón, llama a esta función". Esa función es un **[callback](https://www.google.com/search?udm=50&q=Soy%20nuevo%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABcallback%C2%BB%3F%20Expl%C3%ADcalo%20con%20palabras%20sencillas%2C%20una%20analog%C3%ADa%20y%20un%20ejemplo%20corto. "Explícamelo con la IA de Google (AI Mode)")<!--[[callback|callback]]-->**: se la entregas a uikit y uikit la llama cuando ocurre el evento. (También puedes pasarla al crear el botón: `Button("Quit", on_click=app.quit)`.)

`nonlocal count` hace falta porque, sin él, Python pensaría que `count += 1` crea una variable nueva dentro de la función. Con `nonlocal` le dices "usa la `count` de fuera".

Si tu función falla (una [excepción](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20una%20excepci%C3%B3n%20en%20programaci%C3%B3n%20%28try%2Fcatch%29%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B%20y%20en%20Python. "Explícamelo con la IA de Google (AI Mode)")<!--[[exception|excepción]]-->), el error no tumba la ventana: se imprime en la terminal y la interfaz sigue viva.

## 5. Una lista de tareas

Aquí la columna `rows` se vacía y se vuelve a llenar cada vez que cambia la lista. Es la forma más simple de mantener la pantalla igual que los datos.

<!-- example: docs/tutorials/code/python/todo.py -->
```python
# Una lista de tareas muy simple. Ejecútalo con:  python3 todo.py
from pulsar_uikit import App, Button, HStack, Icon, Label, TextField, TextStyle, VStack


def main() -> int:
    tasks = ["Learn uikit", "Write my first app"]  # el estado: una lista de textos
    with App("tutorial-python-todo", "es.example.PythonTodo") as app:
        with app.window("To do", 400, 420):
            with VStack(spacing=12, padding=24):
                Label("To do", style=TextStyle.TITLE1)
                with HStack(spacing=8):
                    field = TextField("New task", fill="x")  # fill="x": ocupa todo el ancho libre
                    add = Button("Add", prominent=True)
                rows = VStack(spacing=6)  # aquí dibujaremos las tareas

        def redraw() -> None:
            # Vacía la columna y vuelve a crear una fila por cada tarea.
            rows.clear()
            for text in tasks:
                row = HStack(spacing=8)
                row.add(Label(text, verbatim=True, fill="x"))
                done = Button("Done", icon=Icon.CHECKMARK)
                done.on_click(lambda text=text: finish(text))  # lambda: una mini-función; text=text recuerda ESTA tarea
                row.add(done)
                rows.add(row)

        def finish(text: str) -> None:
            tasks.remove(text)
            redraw()

        @add.on_click
        def _add() -> None:
            text = field.text.strip()
            if text:
                tasks.append(text)
                field.text = ""
                redraw()

        redraw()
        return app.run()


if __name__ == "__main__":
    raise SystemExit(main())
```

![Lista con dos tareas, cada una con un botón Done](../../images/tutorials/python-todo.png)

Fíjate en `lambda text=text: finish(text)`: una [lambda](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABlambda%C2%BB%20en%20C%2B%2B%3F%20Expl%C3%ADcalo%20paso%20a%20paso%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20un%20ejemplo%20corto%20de%20c%C3%B3digo. "Explícamelo con la IA de Google (AI Mode)")<!--[[lambda|lambda]]--> es una función diminuta sin nombre. El `text=text` es un truco para que cada botón recuerde **su** tarea (si lo quitas, todos los botones recordarían la última).

## 6. Comparación: el mismo contador en tres lenguajes

| | C++ | Python | Rust |
|---|---|---|---|
| Cómo se arranca | se compila y se ejecuta el binario | `python3 contador.py` | `cargo run` |
| Crear la ventana | `app.createWindow({...})` | `with app.window("Counter", 320, 220):` | `app.window("Counter").size(320, 220)...build()?` |
| Colocar hijos | `VStack({a, b})` | `with VStack(): a; b` | `VStack::new()?.child(&a).child(&b)` |
| Respuesta a un clic | `.onClick([&]{ ... })` | `@boton.on_click` | `.on_click(move \|\| { ... })` |
| El estado | variable capturada | variable + `nonlocal` | `Rc<Cell<i64>>` |
| Errores | excepciones / fallos | excepciones de Python | `Result` y `?` |

Todo lo demás (los widgets, las etiquetas, el modo oscuro, las traducciones) es lo mismo: la librería de abajo es una sola.

## 7. Prueba a cambiar...

1. En `hello.py` cambia `style=TextStyle.TITLE1` por `TextStyle.LARGE_TITLE`: el texto crece.
2. En `counter.py` cambia `count += 1` por `count += 10`: el botón **Add** suma de diez en diez.
3. En `counter.py` quita `prominent=True` del botón **Add**: pierde el color de acento.
4. En `todo.py` cambia la lista inicial `tasks = [...]` por la tuya.
5. En `hello.py` cambia `(... 360, 200)` por `(... 600, 300)`: ventana más grande.

## 8. Si algo falla

* **`LibraryNotFoundError: cannot load libuikit_c (C ABI 1.x). Tried: libuikit_c.so.1, /usr/lib/libuikit_c.so.1 (no such file), ...`**
  Python no encuentra la librería. Instala `pulsar-uikit` o apunta a ella con `UIKIT_C_LIBRARY=/ruta/a/libuikit_c.so.1`. Si pones esa variable y te equivocas en la ruta, el error te lo dirá en vez de buscar en otro sitio.
* **`NoDisplayError: no display: DISPLAY, WAYLAND_DISPLAY and SDL_VIDEO_DRIVER are all unset`**
  Intentas abrir una ventana sin pantalla (por ejemplo, desde una conexión SSH o un contenedor). Ejecútalo en tu escritorio. Para pruebas sin pantalla se usa un servidor gráfico virtual ([Xvfb](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABXvfb%C2%BB%20en%20Linux%20cuando%20desarrollo%20programas%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20los%20comandos%20m%C3%A1s%20b%C3%A1sicos%20de%20ejemplo. "Explícamelo con la IA de Google (AI Mode)")<!--[[xvfb|Xvfb]]-->); el script `tests/isolated-session.sh` del repositorio lo prepara.
* **`ModuleNotFoundError: No module named 'pulsar_uikit'`**
  Falta `PYTHONPATH=bindings/python` (o no has activado el entorno virtual donde lo instalaste).
* **Error "No such file or directory" al instalar con `pip`** dentro de un entorno virtual sin red: usa `--system-site-packages` y `--no-build-isolation`, como arriba.

## 9. Lo que has aprendido

Un binding<!--[[binding|binding]]--> deja usar uikit desde Python; `with` anida widgets; los decoradores `@boton.on_click` registran callbacks<!--[[callback|callbacks]]-->; el estado es una variable normal.

**Siguiente:** [tu primer programa en Rust](rust.md). Referencia completa del binding (en inglés): [bindings/python.md](../../bindings/python.md) y [la API de C](../../bindings/c.md).
