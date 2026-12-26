# Tutorial 1: Hello, world

**What you will get:** open your first window with uikit and understand, line by line, why it appears.

![The "Hello" window with the text "Hello, world!"](../../images/tutorials/01-hello.png)

## 1. Goal

A program that opens a small window with a big piece of text. It is short on purpose: almost everything you see here
shows up in **every** app you will make later.

## 2. New concepts

* An [application (App)](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22application%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[app|application (App)]]--> is the whole program while it runs. In uikit there is an object called `App` that works like
  the conductor of an orchestra: it keeps the windows and listens to what the user does.
* A [window](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22window%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[window|window]]--> is the rectangle with a title bar you see on the desktop. Your `App` creates the windows.
* A [widget](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22widget%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[widget|widget]]--> is each piece of the interface: a text, a button, a checkbox. A window is full of widgets the way a
  wall is made of bricks.
* A [VStack](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22VStack%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[vstack|VStack]]--> is a widget that **stacks** other widgets one under the other (the V is for vertical).
* A [Label](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22Label%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[label|Label]]--> is a widget that shows a piece of text the user cannot edit.
* [padding](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22padding%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[padding|padding]]--> is the empty space around the content, so it does not stick to the edge.
* [main](https://www.google.com/search?udm=50&q=I%20want%20to%20learn%20C%2B%2B%20from%20scratch%3A%20what%20is%20%22main%20function%22%2C%20what%20is%20it%20for%3F%20Show%20me%20a%20minimal%20example%20explained%20line%20by%20line. "Explain it with Google's AI (AI Mode)")<!--[[main-function|main]]--> is the function every [C++](https://www.google.com/search?udm=50&q=I%20want%20to%20learn%20C%2B%2B%20from%20scratch%3A%20what%20is%20%22C%2B%2B%22%2C%20what%20is%20it%20for%3F%20Show%20me%20a%20minimal%20example%20explained%20line%20by%20line. "Explain it with Google's AI (AI Mode)")<!--[[cpp|C++]]--> program starts from.

## 3. The complete code

The file is [`docs/tutorials/code/01-hello.cpp`](../../tutorials/code/01-hello.cpp). Every line has its comment
(whatever follows `//` is ignored by the [compiler](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20using%20Linux%20%28Arch%20or%20Debian%29.%20Explain%20what%20%22compiler%22%20is%2C%20what%20it%20is%20for%20when%20programming%20and%20how%20it%20is%20used%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[compiler|compiler]]-->: it is a note for people).

<!-- example: docs/tutorials/code/01-hello.cpp -->
```cpp
// Tutorial 1: Hello, world. A window with some text.
#include <uikit/uikit.hpp>  // Brings in all of uikit: windows, buttons, text...

using namespace uikit;  // So we can write Label instead of uikit::Label.

int main() {  // Every C++ program starts here.
    // The App is the "conductor": it keeps the windows and listens to the user.
    App app("tutorial-hello", "es.example.TutorialHello");

    // We ask for a window: title and size in points. We get back a reference (&) to it.
    auto& window = app.createWindow({.title = "Hello", .width = 360, .height = 200});

    // Content: a vertical stack with one big text, with 24 points of margin around it.
    window.setContent(VStack({Label("Hello, world!").font(TextStyle::Title1)}).padding(24));

    return app.run();  // Opens the window and waits until you close it. Returns 0 if all went well.
}
```

## 4. What it does, step by step

1. `#include <uikit/uikit.hpp>` is an [#include](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20complete%20beginner%20what%20%22include%22%20is%20in%20C%2B%2B%20programming%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[include|#include]]-->: it pastes here the content of another file, a
   [header](https://www.google.com/search?udm=50&q=I%20want%20to%20learn%20C%2B%2B%20from%20scratch%3A%20what%20is%20%22header%22%2C%20what%20is%20it%20for%3F%20Show%20me%20a%20minimal%20example%20explained%20line%20by%20line. "Explain it with Google's AI (AI Mode)")<!--[[header|header]]--> that *describes* what uikit can do. Without this line the compiler would not know what `Label` is.
2. `using namespace uikit;` opens a [namespace](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22namespace%22%20mean%20in%20C%2B%2B%3F%20Explain%20it%20step%20by%20step%2C%20with%20a%20real-life%20analogy%20and%20a%20short%20code%20example. "Explain it with Google's AI (AI Mode)")<!--[[namespace|namespace]]-->. Everything in uikit lives in a "folder" called `uikit`; with this
   line we do not have to type `uikit::` in front of every name.
3. `int main()` is the entry point. When you run the program, the system calls this function. It returns an [integer](https://www.google.com/search?udm=50&q=I%20want%20to%20learn%20C%2B%2B%20from%20scratch%3A%20what%20is%20%22integer%22%2C%20what%20is%20it%20for%3F%20Show%20me%20a%20minimal%20example%20explained%20line%20by%20line. "Explain it with Google's AI (AI Mode)")<!--[[integer|integer]]-->
   (`int`): `0` means "all went well".
4. `App app("tutorial-hello", "es.example.TutorialHello");` creates the app. It is a [variable](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22variable%22%20mean%20in%20C%2B%2B%3F%20Explain%20it%20step%20by%20step%2C%20with%20a%20real-life%20analogy%20and%20a%20short%20code%20example. "Explain it with Google's AI (AI Mode)")<!--[[variable|variable]]--> named `app` of type
   `App`. The first text is an internal name (used, for example, to store settings). The second is the
   [app identifier](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22app%20id%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[app-id|app identifier]]-->, written in [reverse DNS](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22reverse-DNS%20naming%22%20mean%3F%20Explain%20it%20in%20plain%20words%2C%20with%20an%20analogy%20and%20a%20short%20example. "Explain it with Google's AI (AI Mode)")<!--[[reverse-dns|reverse DNS]]--> style: the desktop uses it to know which icon to
   show.
5. `auto& window = app.createWindow({...})` asks the app for a window. Between the braces we write the options by name
   (`.title`, `.width`, `.height`), a way of saying "title is this, width is this" called a
   [designated initializer](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22designated%20initializer%22%20mean%20in%20C%2B%2B%3F%20Explain%20it%20step%20by%20step%2C%20with%20a%20real-life%20analogy%20and%20a%20short%20code%20example. "Explain it with Google's AI (AI Mode)")<!--[[designated-initializer|designated initializer]]-->. Sizes are in [points](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22point%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[point|points]]-->, not pixels, so the window looks
   the same size on normal and on very sharp screens. `auto` means "work out the type yourself", and `&` means that
   `window` **is the window itself**, not a copy (it is a [reference](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20complete%20beginner%20what%20%22reference%22%20is%20in%20C%2B%2B%20programming%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[reference|reference]]-->).
6. `window.setContent(...)` says what is inside the window. Here a `VStack` with a single child, a `Label`.
   `.font(TextStyle::Title1)` and `.padding(24)` are [modifiers](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22modifier%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[modifier|modifiers]]-->: you write them one after the other (a
   [fluent interface](https://www.google.com/search?udm=50&q=I%20want%20to%20learn%20C%2B%2B%20from%20scratch%3A%20what%20is%20%22fluent%20API%22%2C%20what%20is%20it%20for%3F%20Show%20me%20a%20minimal%20example%20explained%20line%20by%20line. "Explain it with Google's AI (AI Mode)")<!--[[fluent-api|fluent interface]]-->) and each changes one detail.
7. `return app.run();` is the magic moment. `run` opens the window and enters the [event loop](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22event%20loop%22%20is%20in%20computing%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[event-loop|event loop]]-->: an endless
   wait in which the program handles clicks, keys and redraws, until you close the last window. In the meantime the
   program "is inside `run`".

The structure ends up like a Russian doll:

```
App
└── Window "Hello"
    └── VStack  (padding 24)
        └── Label "Hello, world!"
```

This is called the [widget tree](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22widget%20tree%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[widget-tree|widget tree]]-->, explained in [Concepts: the widget tree](../concepts/01-widget-tree.md).

## 5. Build and run

If you do not have the tools yet, first follow [Install](../start/install.md) and [Your first app](../start/first-app.md).

**Option A: your own folder.** Create a folder with two files. `main.cpp` is the code above. `CMakeLists.txt` is the
recipe for [CMake](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22CMake%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[cmake|CMake]]--> (explained in [Your first app](../start/first-app.md)):

```cmake
cmake_minimum_required(VERSION 3.21)
project(hello CXX)
find_package(uikit REQUIRED)
add_executable(hello main.cpp)
target_link_libraries(hello PRIVATE uikit::uikit)
```

```sh
cmake -S . -B build -G Ninja     # prepares (configures) the project in the build folder
cmake --build build              # compiles
./build/hello                    # runs
```

**Option B: the tutorials folder** of the repository, which builds them all at once:

```sh
cmake -S docs/tutorials -B build/tutorials -G Ninja
cmake --build build/tutorials
./build/tutorials/tutorial-01-hello
```

## 6. What you will see

A 360x200 point window titled "Hello" with the big text "Hello, world!" at the top left. You can move it, resize it
and close it. When you close it, the program ends by itself.

## 7. Try changing...

Every change below has really been compiled. Rebuild after each one (`cmake --build build`).

1. Change `TextStyle::Title1` to `TextStyle::LargeTitle`: the text gets even bigger.
2. Add a second text: `VStack({Label("Hello, world!").font(TextStyle::Title1), Label("My first window").secondary()})`.
   `.secondary()` paints it a softer grey.
3. Change `.padding(24)` to `.padding(60)` and watch it move away from the edge.
4. Change `.width = 360` to `.width = 600`: the window is born wider.

## 8. If something fails

* **`expected ';' before '}' token`**: a semicolon is missing at the end of a line. The compiler points at the place
  *after* the missing one; look at the line before the one it shows.
* **`'Lable' was not declared in this scope`**: you misspelled a name (`Lable` instead of `Label`). C++ tells upper and
  lower case apart and does not forgive typos.
* **`fatal error: uikit/uikit.hpp: No such file or directory`**: the compiler cannot find uikit. Check that it is
  installed ([Install](../start/install.md)) and that you build with CMake, which tells it where to look.
* **`Could not find a package configuration file provided by "uikit"`**: CMake cannot find uikit; same cause. If you
  have it in another folder, give it with `-DCMAKE_PREFIX_PATH=/path/of/the/install`.
* The window does not appear and there is no error: are you in a session without a screen (for example over SSH)? uikit
  needs a desktop.

## 9. What you have learned

A uikit program is always: create an `App`, ask it for a window, give the window content and call `run`. The content is
a tree of widgets.

[Index](../README.md) | Next: [Tutorial 2: A counter](02-counter.md)
