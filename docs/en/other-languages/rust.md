# Your first program in Rust

**What you will get:** a uikit window made with [Rust](https://www.google.com/search?udm=50&q=I%27m%20learning%20Rust%20from%20scratch.%20What%20is%20%22Rust%22%3F%20Explain%20it%20with%20a%20real-life%20analogy%20and%20a%20short%20commented%20example. "Explain it with Google's AI (AI Mode)")<!--[[rust|Rust]]-->, a working counter, and a clear idea of three things that look different in Rust: errors (`Result` and `?`), closures and ownership of values.

> It may help to read [your first program in Python](python.md) first: it explains the same background (what a [binding](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22binding%22%20mean%20in%20C%2B%2B%3F%20Explain%20it%20step%20by%20step%2C%20with%20a%20real-life%20analogy%20and%20a%20short%20code%20example. "Explain it with Google's AI (AI Mode)")<!--[[binding|binding]]--> is, the `libuikit_c` library), so we do not repeat it all. You only need to know what a variable and a function are.

## 1. How Rust fits with uikit

As in Python, Rust does not talk to C++ directly: it uses the [C API](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20complete%20beginner%20what%20%22C%20API%22%20is%20in%20C%2B%2B%20programming%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[c-api|C API]]--> of `libuikit_c`. There are two [crates](https://www.google.com/search?udm=50&q=I%27m%20learning%20Rust%20from%20scratch.%20What%20is%20%22crate%22%3F%20Explain%20it%20with%20a%20real-life%20analogy%20and%20a%20short%20commented%20example. "Explain it with Google's AI (AI Mode)")<!--[[crate|crates]]--> (a *crate* is a Rust package) in `bindings/rust`:

| Crate | What it is for |
|---|---|
| `pulsar-uikit-sys` | The "raw" C functions. They are `unsafe` (the compiler cannot check them). Do not use it unless you want to write your own wrapper. |
| `pulsar-uikit` | **The one you use.** It wraps the above safely: chained builders, closures and errors as `Result`. |

Neither depends on anything but the standard library, so they build offline.

## 2. What you need

1. **Rust and [Cargo](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22Cargo%22%20is%20in%20the%20Rust%20language%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[cargo|Cargo]]-->.** Cargo is Rust's tool that creates projects, downloads dependencies, compiles and runs. Install it with `rustup` (what the Rust project recommends, see rustup.rs) or with your package manager: on Arch, `sudo pacman -S rust`. Check:

   ```sh
   cargo --version
   ```

2. **The library `libuikit_c.so.1`** and where to find it. If you installed `pulsar-uikit` and it ships the C API, Cargo finds it by itself with [pkg-config](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20pkg-config%20is%20on%20Linux%2C%20what%20it%20is%20for%20when%20compiling%20programs%20and%20how%20to%20use%20it%2C%20with%20a%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[pkg-config|pkg-config]]--> (`pkg-config --libs uikit-c`). If not (check with `pkg-config --modversion uikit-c`), build it from source as explained in [the Python page](python.md#2-what-you-need) and tell Cargo where it is:

   ```sh
   export UIKIT_C_LIB_DIR=$PWD/build/src/capi                       # to build (link)
   export LD_LIBRARY_PATH=$PWD/build/src/capi:$PWD/build/src         # to run
   ```

   (The second is only needed with an uninstalled library: the same idea as `UIKIT_C_LIBRARY` in Python.)

## 3. Creating your project from scratch

```sh
cargo new my-app
cd my-app
cargo add --path /path/to/pulsar-uikit/bindings/rust/pulsar-uikit
```

`cargo new` creates a folder with `Cargo.toml` (the project's ID card: name and dependencies) and `src/main.rs`. `cargo add --path` writes into `Cargo.toml` a line like this one, which says "my program uses the `pulsar-uikit` crate found in that folder":

```toml
[dependencies]
pulsar-uikit = { version = "0.5.5", path = "/path/to/pulsar-uikit/bindings/rust/pulsar-uikit" }
```

Paste the code below into `src/main.rs` and run `cargo run`. This route was tested end to end: create the project, add the dependency, compile and link.

## 4. Hello world, line by line

The same program is in the repository as `docs/tutorials/code/rust/src/bin/hello.rs` (a project with several programs; `cargo run --bin hello` picks one).

<!-- example: docs/tutorials/code/rust/src/bin/hello.rs -->
```rust
// Hello world with Rust. Run it with:  cargo run --bin hello
use pulsar_uikit::*;  // brings in App, Label, Button, VStack...

// Result<()> means "either all goes well, or I give you back an Error". The ? sign below passes the error upwards.
fn main() -> Result<()> {
    let app = App::new("tutorial-rust-hello", Some("es.example.RustHello"))?;  // the whole program
    let quit = app.handle();  // a "remote control" for the app that the button can keep
    let title = Label::new("Hello, world!")?.style(TextStyle::Title1);  // each .method() tunes the widget
    let button = Button::new("Quit")?.prominent().on_click(move || {
        // this is a closure: a function without a name; "move" hands it the remote control
        let _ = quit.quit(0);
    });
    let ui = VStack::new()?.spacing(12.0).padding(24.0).child(&title).child(&button);  // the column
    let _window = app.window("Hello").size(360, 200).content(ui).build()?;  // the window; it lives while _window exists
    std::process::exit(app.run());  // event loop until the window closes
}
```

![A window with the text Hello, world! and a Quit button](../../images/tutorials/rust-hello.png)

Three Rust ideas that appear:

**Errors as values: `Result` and `?`.** Rust has no exceptions. A function that can fail returns a [`Result`](https://www.google.com/search?udm=50&q=I%27m%20learning%20Rust%20from%20scratch.%20What%20is%20%22Result%22%3F%20Explain%20it%20with%20a%20real-life%20analogy%20and%20a%20short%20commented%20example. "Explain it with Google's AI (AI Mode)")<!--[[result-type|`Result`]]-->: a box that holds either the good value (`Ok`) or an error (`Err`). A `?` after a call means "if it went well, take the value out; if it went badly, end this function and pass the error upwards". So `main` returns `Result<()>` and, if something fails (say there is no screen), the program stops with the error message.

**Chained constructors (*builders*).** `Label::new("...")?.style(...)`: each `.method()` tunes something and hands the widget back so you can keep chaining. It is like ordering a coffee: "with milk, no sugar, large". The common settings (`padding`, `width`, `fill`...) work on every widget because they live in a [trait](https://www.google.com/search?udm=50&q=I%27m%20learning%20Rust%20from%20scratch.%20What%20is%20%22trait%22%3F%20Explain%20it%20with%20a%20real-life%20analogy%20and%20a%20short%20commented%20example. "Explain it with Google's AI (AI Mode)")<!--[[trait|trait]]--> called `WidgetExt`: a *trait* is a list of abilities that a type promises to have.

**[Closures](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22closure%22%20is%20in%20the%20Rust%20language%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[closure|Closures]]-->.** `move || { ... }` is a function without a name that can carry values from around it. Here the button keeps a closure as its [callback](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22callback%22%20mean%3F%20Explain%20it%20in%20plain%20words%2C%20with%20an%20analogy%20and%20a%20short%20example. "Explain it with Google's AI (AI Mode)")<!--[[callback|callback]]-->. The word `move` means "this closure keeps what it uses".

## 5. Ownership: why there are so many `clone()`s

In Rust every value has **one owner**, and when the owner goes away the value is cleaned up. Think of a library book: it is yours; if you give it to a friend, you no longer have it. This is called [ownership](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22ownership%22%20is%20in%20the%20Rust%20language%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[ownership|ownership]]-->, and it is what lets Rust have no garbage collector and no memory errors.

For a counter we need **several** closures (one per button) to share the same number. Rust asks you to say so explicitly:

* `Rc<...>` ([Rc](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20Rc%20and%20Cell%20are%20in%20Rust%2C%20what%20they%20are%20for%20and%20when%20to%20use%20them%2C%20with%20an%20everyday%20analogy%20and%20a%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[rc-cell|Rc]]-->) = a value with several owners at once (it counts them and cleans up when the last one leaves).
* `Cell<...>` = a box where the number can change even though the `Rc` is shared.
* `.clone()` on an `Rc` or on a widget does not copy the data: it creates **another hand holding the same thing**. It is cheap. That is why each closure does its `clone()` before the `move`.

## 6. A counter

<!-- example: docs/tutorials/code/rust/src/bin/counter.rs -->
```rust
// A counter. Run it with:  cargo run --bin counter
use std::cell::Cell;
use std::rc::Rc;

use pulsar_uikit::*;

fn main() -> Result<()> {
    let app = App::new("tutorial-rust-counter", Some("es.example.RustCounter"))?;
    // The state. Rc = several owners at once; Cell = the number can change even though it is shared.
    let count = Rc::new(Cell::new(0i64));
    let label = Label::new("0")?.style(TextStyle::LargeTitle).verbatim();
    let plus = Button::new("Add")?.icon(Icon::Plus).prominent();
    let minus = Button::new("Subtract")?.icon(Icon::Minus);
    let reset = Button::new("Reset")?.tooltip("Back to zero").enabled(false);

    // "show" puts the number on screen. Each closure keeps its own copy (clone) of what it uses.
    let show = {
        let (count, label, reset) = (count.clone(), label.clone(), reset.clone());
        move || {
            let _ = label.set_text(&count.get().to_string());
            let _ = reset.set_enabled(count.get() != 0);
        }
    };
    // "change" makes a closure for each button: adds delta, or goes back to zero if delta is 0.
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

![Counter with the Subtract and Add buttons](../../images/tutorials/rust-counter.png)

To run it from the repository:

```sh
cd docs/tutorials/code/rust
cargo run --bin counter
```

The widgets of this crate cannot be moved to another thread (the compiler prevents it: they are `!Send`). That is a safeguard: the interface is only touched from the main thread. To ask for something from another thread there is `post()`, which does allow it.

## 7. Comparison: the same counter in three languages

| | C++ | Python | Rust |
|---|---|---|---|
| How it starts | compile, then run the binary | `python3 counter.py` | `cargo run` |
| Creating the window | `app.createWindow({...})` | `with app.window("Counter", 320, 220):` | `app.window("Counter").size(320, 220)...build()?` |
| Placing children | `VStack({a, b})` | `with VStack(): a; b` | `VStack::new()?.child(&a).child(&b)` |
| Reacting to a click | `.onClick([&]{ ... })` | `@button.on_click` | `.on_click(move \|\| { ... })` |
| The state | a captured variable | a variable + `nonlocal` | `Rc<Cell<i64>>` |
| Errors | exceptions / crashes | Python exceptions | `Result` and `?` |

## 8. Try changing...

1. In `hello.rs` change `TextStyle::Title1` to `TextStyle::LargeTitle`.
2. In `counter.rs` change `change(1)` to `change(5)`: **Add** counts by fives.
3. In `counter.rs` remove `.prominent()` from the **Add** button.
4. In `hello.rs` change `.size(360, 200)` to `.size(600, 300)`.

## 9. If something fails

* **`warning: pulsar-uikit-sys@0.5.5: pkg-config could not find uikit-c; linking -luikit_c from the default paths. Install the pulsar-uikit package, or set UIKIT_C_LIB_DIR / PKG_CONFIG_PATH.`**, followed by **`ld.lld: error: unable to find library -luikit_c`**: the compiler cannot find the library. Install the package or export `UIKIT_C_LIB_DIR` as in section 2.
* **`error while loading shared libraries: libuikit_c.so.1: cannot open shared object file`** when *running*: it compiled fine, but at start-up the program does not know where the library is. Export `LD_LIBRARY_PATH` (only if you use an uninstalled copy).
* **`error[E0599]: no method named 'handle' found for enum 'std::result::Result<T, E>'`**: you left out the `?` after `App::new(...)`. Without it you hold the `Result` box, not the app. Add the `?`.
* **No screen** (SSH, container): the program ends with a `NoDisplay` error. Run it on the desktop; for tests there is `tests/isolated-session.sh`, which uses a virtual graphics server ([Xvfb](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22Xvfb%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[xvfb|Xvfb]]-->).

## 10. What you have learned

A safe crate wraps the library; `?` passes errors up; closures are callbacks<!--[[callback|callbacks]]--> that carry their data; `Rc` and `clone()` share ownership; and the compiler protects you.

Full reference (English): [bindings/rust.md](../../bindings/rust.md). **Next:** [FAQ](../help/faq.md).
