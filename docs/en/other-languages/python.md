# Your first program in Python

**What you will get:** a uikit window made with Python in about 15 lines, an explanation of every line, and then a counter and a to-do list. You do not need to know C++.

> If you have not read anything about uikit yet, start with [what is uikit](../start/what-is-uikit.md). All you need here is the basics of [Python](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22Python%22%20is%20in%20Python%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[python|Python]]-->: variables, functions and `if`.

## 1. What a "binding" is and why it exists

uikit is written in C++. That does not stop you from using it from other languages: there is a **[binding](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22binding%22%20mean%20in%20C%2B%2B%3F%20Explain%20it%20step%20by%20step%2C%20with%20a%20real-life%20analogy%20and%20a%20short%20code%20example. "Explain it with Google's AI (AI Mode)")<!--[[binding|binding]]-->**, a piece of code that lets one language talk to a library written in another. Picture an interpreter sitting between two people: you speak Python, uikit speaks C++, and the interpreter passes the messages along.

The interpreter has two halves:

```
 your Python program -> pulsar_uikit (Python module) -> libuikit_c.so.1 -> libuikit.so (C++)
                        uses [[ctypes]] to call           the [[c-api|C API]], a simple
                                                          language everybody understands
```

* `libuikit_c.so.1` is a [shared library](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22shared%20library%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[shared-library|shared library]]--> that comes with the `pulsar-uikit` package. It exposes the [C API](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20complete%20beginner%20what%20%22C%20API%22%20is%20in%20C%2B%2B%20programming%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[c-api|C API]]-->: plain functions such as "create a button" or "change the text of this label".
* `pulsar_uikit` is a Python [module](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20a%20module%20is%20in%20Python%20and%20how%20it%20is%20imported%20with%20import%2C%20with%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[module|module]]--> that uses **[ctypes](https://www.google.com/search?udm=50&q=I%27m%20learning%20Python%20from%20scratch.%20What%20is%20%22ctypes%22%20and%20what%20is%20it%20for%3F%20Explain%20it%20with%20an%20analogy%20and%20a%20short%20commented%20example. "Explain it with Google's AI (AI Mode)")<!--[[ctypes|ctypes]]-->** (it ships with Python, nothing to install) to call those functions, and presents them in a "Pythonic" way: classes, `with` blocks and decorators.

There is nothing to compile to use the module: it is plain Python.

## 2. What you need

1. **Python 3.9 or newer.** Check it in a [terminal](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20using%20Linux%20%28Arch%20or%20Debian%29.%20Explain%20what%20%22terminal%22%20is%2C%20what%20it%20is%20for%20when%20programming%20and%20how%20it%20is%20used%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[terminal|terminal]]-->:

   ```sh
   python3 --version
   ```

2. **The library `libuikit_c.so.1`.** Check whether you have it:

   ```sh
   ls /usr/lib/libuikit_c.so.1
   ```

   If the command says "No such file or directory", your installed `pulsar-uikit` predates the C API. Build it from source (inside the `pulsar-uikit` repository folder; the dependencies are listed in the [install guide](../start/install.md)):

   ```sh
   cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DUIKIT_BUILD_TESTS=OFF -DUIKIT_BUILD_APPS=OFF
   cmake --build build
   ```

   The library ends up in `build/src/capi/libuikit_c.so.1`. Tell Python where it is with an [environment variable](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20using%20Linux%20%28Arch%20or%20Debian%29.%20Explain%20what%20%22environment%20variable%22%20is%2C%20what%20it%20is%20for%20when%20programming%20and%20how%20it%20is%20used%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[environment-variable|environment variable]]-->:

   ```sh
   export UIKIT_C_LIBRARY=$PWD/build/src/capi/libuikit_c.so.1
   export LD_LIBRARY_PATH=$PWD/build/src/capi:$PWD/build/src
   ```

3. **The `pulsar_uikit` module.** It is not in the distributions yet, so you have two options:

   * **Use it from the source tree** (simplest). From the repository root:

     ```sh
     PYTHONPATH=bindings/python python3 your_program.py
     ```

     `PYTHONPATH` is a list of extra folders where Python looks for modules.
   * **Install it in a [virtual environment](https://www.google.com/search?udm=50&q=I%27m%20learning%20Python%20from%20scratch.%20What%20is%20%22virtual%20environment%22%20and%20what%20is%20it%20for%3F%20Explain%20it%20with%20an%20analogy%20and%20a%20short%20commented%20example. "Explain it with Google's AI (AI Mode)")<!--[[virtual-environment|virtual environment]]-->**: a separate folder with its own copy of Python and its own packages, so you do not mess up the system. With [pip](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22pip%22%20is%20in%20Python%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[pip|pip]]-->:

     ```sh
     python3 -m venv --system-site-packages my-env
     my-env/bin/pip install --no-build-isolation --no-deps bindings/python
     my-env/bin/python your_program.py
     ```

     (`--system-site-packages` and `--no-build-isolation` make `pip` use the system's `setuptools` so it does not need the internet; if you are online, `python3 -m venv my-env` and `pip install bindings/python` work too.) This exact combination was tested: `import pulsar_uikit` works inside the environment.

To check that everything is in place:

```sh
PYTHONPATH=bindings/python python3 -c "import pulsar_uikit; print(pulsar_uikit.library_version())"
```

It must print a version number (for example `0.5.5`).

## 3. Hello world, line by line

<!-- example: docs/tutorials/code/python/hello.py -->
```python
# Hello world with Python. Run it with:  python3 hello.py
from pulsar_uikit import App, Button, Label, TextStyle, VStack  # we import the pieces we use


def main() -> int:
    # App is the whole program. "with" makes sure it is cleaned up at the end.
    with App("tutorial-python-hello", "es.example.PythonHello") as app:
        # A window of 360 x 200 points. Whatever we create inside the "with" goes inside it.
        with app.window("Hello", 360, 200):
            with VStack(spacing=12, padding=24):  # a vertical column
                Label("Hello, world!", style=TextStyle.TITLE1)  # the big text
                Button("Quit", prominent=True, on_click=app.quit)  # pressing it closes the app
        return app.run()  # starts the event loop until the window closes


if __name__ == "__main__":  # only when this file is launched directly
    raise SystemExit(main())
```

To run it (from the repository root, with the library reachable as in the previous section):

```sh
PYTHONPATH=bindings/python python3 docs/tutorials/code/python/hello.py
```

You will see a window like this (dark or light, depending on your desktop):

![A window with the text Hello, world! and a Quit button](../../images/tutorials/python-hello.png)

Two Python ideas that show up here and you may not know yet:

**The `with` block ([context manager](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20the%20with%20block%20%28context%20manager%29%20is%20in%20Python%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[context-manager|context manager]]-->).** `with something:`<!--[[context-manager|`with something:`]]--> means "prepare `something`, run the indented lines below it and, whatever happens, clean it up at the end". Like walking into a room: you open the door when you enter and close it when you leave. In uikit we use it in two ways: `with App(...)` so the application shuts down properly, and `with VStack(...)` to say "everything you create in here goes inside this column". That is why there is no `column.add(label)`: it is enough to create the label inside the `with`.

**Named arguments.** `Label("Hello", style=TextStyle.TITLE1)`: `style=` is a named argument. Look settings (`padding=24`, `spacing=12`, `fill="x"`, `tooltip="..."`) are passed that way.

And one uikit idea: the [event loop](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22event%20loop%22%20is%20in%20computing%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[event-loop|event loop]]--> (`app.run()`) is a hidden infinite `while` that waits for something to happen (a click, a key) and tells your code. It only ends when the last window closes.

## 4. A counter: variables, clicks and decorators

An interesting program does things when you touch something. Here we have a [variable](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22variable%22%20mean%20in%20C%2B%2B%3F%20Explain%20it%20step%20by%20step%2C%20with%20a%20real-life%20analogy%20and%20a%20short%20code%20example. "Explain it with Google's AI (AI Mode)")<!--[[variable|variable]]--> (`count`) that is the program's **[state](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22state%22%20mean%3F%20Explain%20it%20in%20plain%20words%2C%20with%20an%20analogy%20and%20a%20short%20example. "Explain it with Google's AI (AI Mode)")<!--[[state|state]]-->**: what it remembers. Each button has a function that changes that state and refreshes what is on screen.

<!-- example: docs/tutorials/code/python/counter.py -->
```python
# A counter: a button changes a variable and we update the text. Run it with:  python3 counter.py
from pulsar_uikit import App, Button, HStack, Icon, Label, TextStyle, VStack


def main() -> int:
    count = 0  # the STATE: the number we show
    with App("tutorial-python-counter", "es.example.PythonCounter") as app:
        with app.window("Counter", 320, 220):
            with VStack(spacing=16, padding=24, align=("center", "center")):
                label = Label("0", style=TextStyle.LARGE_TITLE, verbatim=True)  # verbatim: it is data, never translated
                with HStack(spacing=8):
                    minus = Button("Subtract", icon=Icon.MINUS)
                    plus = Button("Add", icon=Icon.PLUS, prominent=True)
                reset = Button("Reset", tooltip="Back to zero", enabled=False)  # starts disabled

        def show() -> None:
            # Puts on screen what the variable says.
            label.text = str(count)
            reset.enabled = count != 0

        @plus.on_click  # a "decorator": registers the function below as the click answer
        def _add() -> None:
            nonlocal count  # we want to change the outer variable, not create a new one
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

![Counter with the Subtract and Add buttons](../../images/tutorials/python-counter.png)

The **[decorators](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20a%20decorator%20%28%40%29%20is%20in%20Python%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example%20with%20a%20button. "Explain it with Google's AI (AI Mode)")<!--[[decorator|decorators]]-->** are those lines starting with `@`. Writing

```python
@plus.on_click
def _add():
    ...
```

is the same as writing the function and then saying `plus.on_click(_add)`: "when this button is pressed, call this function". That function is a **[callback](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22callback%22%20mean%3F%20Explain%20it%20in%20plain%20words%2C%20with%20an%20analogy%20and%20a%20short%20example. "Explain it with Google's AI (AI Mode)")<!--[[callback|callback]]-->**: you hand it to uikit and uikit calls it when the event happens. (You can also pass it when you create the button: `Button("Quit", on_click=app.quit)`.)

`nonlocal count` is needed because, without it, Python would think `count += 1` creates a new variable inside the function. With `nonlocal` you say "use the outer `count`".

If your function fails (an [exception](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20an%20exception%20is%20in%20programming%20%28try%2Fcatch%29%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example%20in%20C%2B%2B%20and%20Python. "Explain it with Google's AI (AI Mode)")<!--[[exception|exception]]-->), the error does not bring the window down: it is printed in the terminal and the interface stays alive.

## 5. A to-do list

Here the `rows` column is emptied and filled again every time the list changes. It is the simplest way to keep the screen equal to the data.

<!-- example: docs/tutorials/code/python/todo.py -->
```python
# A very simple to-do list. Run it with:  python3 todo.py
from pulsar_uikit import App, Button, HStack, Icon, Label, TextField, TextStyle, VStack


def main() -> int:
    tasks = ["Learn uikit", "Write my first app"]  # the state: a list of texts
    with App("tutorial-python-todo", "es.example.PythonTodo") as app:
        with app.window("To do", 400, 420):
            with VStack(spacing=12, padding=24):
                Label("To do", style=TextStyle.TITLE1)
                with HStack(spacing=8):
                    field = TextField("New task", fill="x")  # fill="x": takes all the free width
                    add = Button("Add", prominent=True)
                rows = VStack(spacing=6)  # this is where we draw the tasks

        def redraw() -> None:
            # Empties the column and creates one row again for each task.
            rows.clear()
            for text in tasks:
                row = HStack(spacing=8)
                row.add(Label(text, verbatim=True, fill="x"))
                done = Button("Done", icon=Icon.CHECKMARK)
                done.on_click(lambda text=text: finish(text))  # lambda: a tiny function; text=text remembers THIS task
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

![A list with two tasks, each with a Done button](../../images/tutorials/python-todo.png)

Look at `lambda text=text: finish(text)`: a [lambda](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22lambda%22%20mean%20in%20C%2B%2B%3F%20Explain%20it%20step%20by%20step%2C%20with%20a%20real-life%20analogy%20and%20a%20short%20code%20example. "Explain it with Google's AI (AI Mode)")<!--[[lambda|lambda]]--> is a tiny function without a name. The `text=text` is a trick so that each button remembers **its own** task (without it, every button would remember the last one).

## 6. Comparison: the same counter in three languages

| | C++ | Python | Rust |
|---|---|---|---|
| How it starts | compile, then run the binary | `python3 counter.py` | `cargo run` |
| Creating the window | `app.createWindow({...})` | `with app.window("Counter", 320, 220):` | `app.window("Counter").size(320, 220)...build()?` |
| Placing children | `VStack({a, b})` | `with VStack(): a; b` | `VStack::new()?.child(&a).child(&b)` |
| Reacting to a click | `.onClick([&]{ ... })` | `@button.on_click` | `.on_click(move \|\| { ... })` |
| The state | a captured variable | a variable + `nonlocal` | `Rc<Cell<i64>>` |
| Errors | exceptions / crashes | Python exceptions | `Result` and `?` |

Everything else (widgets, labels, dark mode, translations) is the same: the library underneath is one.

## 7. Try changing...

1. In `hello.py` change `style=TextStyle.TITLE1` to `TextStyle.LARGE_TITLE`: the text grows.
2. In `counter.py` change `count += 1` to `count += 10`: **Add** now counts by tens.
3. In `counter.py` remove `prominent=True` from the **Add** button: it loses the accent colour.
4. In `todo.py` replace the initial `tasks = [...]` list with your own.
5. In `hello.py` change `(... 360, 200)` to `(... 600, 300)`: a bigger window.

## 8. If something fails

* **`LibraryNotFoundError: cannot load libuikit_c (C ABI 1.x). Tried: libuikit_c.so.1, /usr/lib/libuikit_c.so.1 (no such file), ...`**
  Python cannot find the library. Install `pulsar-uikit` or point at it with `UIKIT_C_LIBRARY=/path/to/libuikit_c.so.1`. If you set that variable and get the path wrong, the error says so instead of silently looking elsewhere.
* **`NoDisplayError: no display: DISPLAY, WAYLAND_DISPLAY and SDL_VIDEO_DRIVER are all unset`**
  You are trying to open a window with no screen (over SSH, in a container...). Run it on your desktop. For tests without a screen a virtual graphics server ([Xvfb](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22Xvfb%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[xvfb|Xvfb]]-->) is used; the repository's `tests/isolated-session.sh` sets one up.
* **`ModuleNotFoundError: No module named 'pulsar_uikit'`**
  `PYTHONPATH=bindings/python` is missing (or you have not activated the virtual environment where you installed it).
* **"No such file or directory" / "Cannot import 'setuptools.build_meta'" when installing with `pip`** in a virtual environment without internet: use `--system-site-packages` and `--no-build-isolation`, as above.

## 9. What you have learned

A binding<!--[[binding|binding]]--> lets you use uikit from Python; `with` nests widgets; the `@button.on_click` decorators register callbacks<!--[[callback|callbacks]]-->; the state is an ordinary variable.

**Next:** [your first program in Rust](rust.md). Full binding reference (English): [bindings/python.md](../../bindings/python.md) and [the C API](../../bindings/c.md).
