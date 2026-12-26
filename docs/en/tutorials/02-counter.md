# Tutorial 2: A counter

**What you will get:** a window with a number and buttons that raise it, lower it and reset it. Here you learn the most
important idea of every interface: **reacting to what the user does**.

![The counter with the Subtract, Add and Reset buttons](../../images/tutorials/02-counter.png)

## 1. Goal

A big number in the middle and three buttons. Every click changes the number. It is the "hello world" of interactive apps.

## 2. New concepts

This page has more concepts than usual; go slowly, you do not need to understand everything the first time.

* A [Button](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22Button%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[button|Button]]--> is a widget you can press.
* An [event](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22event%22%20mean%3F%20Explain%20it%20in%20plain%20words%2C%20with%20an%20analogy%20and%20a%20short%20example. "Explain it with Google's AI (AI Mode)")<!--[[event|event]]--> is "something that happened": a click, a key, moving the mouse. The program does not sit watching the
  mouse; uikit notices and tells us.
* A [callback](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22callback%22%20mean%3F%20Explain%20it%20in%20plain%20words%2C%20with%20an%20analogy%20and%20a%20short%20example. "Explain it with Google's AI (AI Mode)")<!--[[callback|callback]]--> is a function you **hand over** so somebody else calls it **when something happens**. It is like
  leaving your phone number with a friend: "call me when you arrive". Here: "call this function when the button is pressed".
* A [lambda](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22lambda%22%20mean%20in%20C%2B%2B%3F%20Explain%20it%20step%20by%20step%2C%20with%20a%20real-life%20analogy%20and%20a%20short%20code%20example. "Explain it with Google's AI (AI Mode)")<!--[[lambda|lambda]]--> is a small **nameless** function written right where it is used. It is the usual way to write callbacks.
* A [capture](https://www.google.com/search?udm=50&q=I%20want%20to%20learn%20C%2B%2B%20from%20scratch%3A%20what%20is%20%22capture%22%2C%20what%20is%20it%20for%3F%20Show%20me%20a%20minimal%20example%20explained%20line%20by%20line. "Explain it with Google's AI (AI Mode)")<!--[[capture|capture]]--> is the list in square brackets `[ ]` at the start of a lambda: what the lambda "takes along" from outside.
* [state](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22state%22%20mean%3F%20Explain%20it%20in%20plain%20words%2C%20with%20an%20analogy%20and%20a%20short%20example. "Explain it with Google's AI (AI Mode)")<!--[[state|state]]--> is what the program remembers (here, the number). In uikit it is a normal [variable](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22variable%22%20mean%20in%20C%2B%2B%3F%20Explain%20it%20step%20by%20step%2C%20with%20a%20real-life%20analogy%20and%20a%20short%20code%20example. "Explain it with Google's AI (AI Mode)")<!--[[variable|variable]]-->.
* A [handle](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22handle%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[handle|handle]]--> is what, for example, `Label(...)` gives you: a small object that **points** to the real widget. Copying the
  handle does not copy the widget: both copies control the same one.
* An [HStack](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22HStack%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[hstack|HStack]]--> stacks widgets horizontally (like a row of buttons).
* A [function](https://www.google.com/search?udm=50&q=I%20want%20to%20learn%20C%2B%2B%20from%20scratch%3A%20what%20is%20%22function%22%2C%20what%20is%20it%20for%3F%20Show%20me%20a%20minimal%20example%20explained%20line%20by%20line. "Explain it with Google's AI (AI Mode)")<!--[[function|function]]--> is a named piece of code you can call as many times as you like.

## 3. The complete code

The file is [`docs/tutorials/code/02-counter.cpp`](../../tutorials/code/02-counter.cpp).

<!-- example: docs/tutorials/code/02-counter.cpp -->
```cpp
// Tutorial 2: A counter. Buttons that change a number.
#include <string>  // For std::string and std::to_string.

#include <uikit/uikit.hpp>

using namespace uikit;

int main() {
    App app("tutorial-counter", "es.example.TutorialCounter");
    auto& window = app.createWindow({.title = "Counter", .width = 320, .height = 220});

    // The STATE of the program: a normal variable that remembers the number. It starts at 0.
    int count = 0;

    // The text that shows the number. .verbatim() = "this is data, do not translate it".
    auto number = Label("0").font(TextStyle::LargeTitle).verbatim();

    // A small function that puts the current value of count on the screen.
    auto show = [&count, number]() mutable { number.setText(std::to_string(count)); };
    // [&count, number] = the lambda "takes along" count by reference (the original) and number by copy (another handle to the same text).

    // Each button gets a callback: a function uikit will call when you press it.
    auto minus = Button("Subtract").onClick([&count, show]() mutable { --count; show(); });
    auto plus = Button("Add").style(ButtonStyle::Prominent).onClick([&count, show]() mutable { ++count; show(); });
    auto reset = Button("Reset").onClick([&count, show]() mutable { count = 0; show(); });

    // We arrange everything: the number on top; below it, the three buttons in a row (HStack).
    window.setContent(VStack({number, HStack({minus, plus, reset}).spacing(8)})
                          .spacing(16)
                          .align(Alignment::Center)
                          .padding(24));
    return app.run();
}
```

## 4. What it does, step by step

### The state

`int count = 0;` is an integer variable. **It is the state**: the only thing the program needs to remember. The screen
does not store the number: it only *shows* it. The true data lives in `count`.

### The text that shows the number

`auto number = Label("0")...` creates the text. `number` is a **handle**: not the text itself, but something like the
remote control of that text. Later we use `number.setText("5")` to change what it says. `.verbatim()` tells uikit this
text is data (a number) and it must not try to translate it.

### The `show` function

```cpp
auto show = [&count, number]() mutable { number.setText(std::to_string(count)); };
```

Slowly. It is a lambda<!--[[lambda|lambda]]--> stored in a variable called `show`.

* `[&count, number]` is the **capture**. The lambda will run later, when `main` has moved on, so it must take along what it
  will use. `&count` means "take the **original** variable" (the `&` is for [reference](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20complete%20beginner%20what%20%22reference%22%20is%20in%20C%2B%2B%20programming%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[reference|reference]]-->): if `count` changes
  outside, the lambda sees it. `number` without `&` means "take a **copy** of the handle", and since copying a handle is
  cheap and it points to the same text, it works just the same.
* `()` is the list of data it receives (none).
* `mutable` lets us use `number.setText(...)`, which *modifies* the text. Without `mutable`, C++ treats captured copies
  as read-only and gives an error (you will see it below in "If something fails").
* `std::to_string(count)` turns the number into text, because a `Label` shows text.

Summary: `show()` puts the current value of `count` on the screen.

### The buttons and their callbacks

```cpp
auto plus = Button("Add").style(ButtonStyle::Prominent).onClick([&count, show]() mutable { ++count; show(); });
```

`.onClick(...)` receives a callback<!--[[callback|callback]]-->: the lambda. uikit **stores** it and does not run it now. When somebody presses the
button, uikit notices the event<!--[[event|event]]--> and calls the lambda. Inside we always do the same two things:

1. change the state (`++count` adds 1);
2. call `show()` so the screen reflects it.

That recipe ("change the data, update the screen") is the one you will use in every app.
`.style(ButtonStyle::Prominent)` just paints the button in the accent colour to make it stand out.

### Arranging everything

`HStack({minus, plus, reset})` puts the three buttons in a row; `VStack({number, ...})` puts the number above them.
`.align(Alignment::Center)` centres them. At the end `return app.run();` starts the usual [event loop](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22event%20loop%22%20is%20in%20computing%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[event-loop|event loop]]-->.

```
Window
└── VStack
    ├── Label "0"
    └── HStack
        ├── Button Subtract
        ├── Button Add
        └── Button Reset
```

## A mini C++ dictionary for this program

Words you have already used without noticing:

* `int count = 0;`: `int` is an [integer](https://www.google.com/search?udm=50&q=I%20want%20to%20learn%20C%2B%2B%20from%20scratch%3A%20what%20is%20%22integer%22%2C%20what%20is%20it%20for%3F%20Show%20me%20a%20minimal%20example%20explained%20line%20by%20line. "Explain it with Google's AI (AI Mode)")<!--[[integer|integer]]--> (a whole number, no decimals).
* `auto number = ...`: [auto](https://www.google.com/search?udm=50&q=I%20want%20to%20learn%20C%2B%2B%20from%20scratch%3A%20what%20is%20%22auto%22%2C%20what%20is%20it%20for%3F%20Show%20me%20a%20minimal%20example%20explained%20line%20by%20line. "Explain it with Google's AI (AI Mode)")<!--[[auto|auto]]--> tells the compiler "work out the type of this variable yourself".
* `std::string` / `std::to_string`: [std::string](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20complete%20beginner%20what%20%22std%3A%3Astring%22%20is%20in%20C%2B%2B%20programming%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[std-string|std::string]]--> is the C++ type that holds text.
* `Alignment::Center`, `ButtonStyle::Prominent`: values of an [enum](https://www.google.com/search?udm=50&q=I%20want%20to%20learn%20C%2B%2B%20from%20scratch%3A%20what%20is%20%22enum%22%2C%20what%20is%20it%20for%3F%20Show%20me%20a%20minimal%20example%20explained%20line%20by%20line. "Explain it with Google's AI (AI Mode)")<!--[[enum|enum]]-->, a closed list of named choices.
* `VStack({number, HStack(...)})`: the braces `{ ... }` make an [initializer list](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20complete%20beginner%20what%20%22initializer%20list%22%20is%20in%20C%2B%2B%20programming%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[initializer-list|initializer list]]-->: the list of children you hand to the stack.
* `return app.run();`: the [value returned](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20complete%20beginner%20what%20%22return%20value%22%20is%20in%20C%2B%2B%20programming%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[return-value|value returned]]--> by `main` is the program's "exit code"; `0` means everything went fine.
* The [CMakeLists.txt](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20using%20Linux%20%28Arch%20or%20Debian%29.%20Explain%20what%20%22CMakeLists.txt%22%20is%2C%20what%20it%20is%20for%20when%20programming%20and%20how%20it%20is%20used%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[cmakelists|CMakeLists.txt]]--> file in the recipe below is the list of instructions for CMake.

## 5. Build and run

In a new folder, save the code as `main.cpp` and this recipe as `CMakeLists.txt`:

```cmake
cmake_minimum_required(VERSION 3.21)
project(counter CXX)
find_package(uikit REQUIRED)
add_executable(counter main.cpp)
target_link_libraries(counter PRIVATE uikit::uikit)
```

```sh
cmake -S . -B build -G Ninja
cmake --build build
./build/counter
```

Or, from the repository: `cmake -S docs/tutorials -B build/tutorials -G Ninja && cmake --build build/tutorials && ./build/tutorials/tutorial-02-counter`.

## 6. What you will see

A window with a big `0` and three buttons: **Subtract**, **Add** (blue) and **Reset**. Press **Add** three times and you
will see `3`; **Reset** goes back to `0`. With the keyboard: Tab moves from button to button and Space or Enter "presses"
the one that has focus.

## 7. Try changing...

1. Make **Add** count by fives: change `++count;` to `count += 5;` in the Add button.
2. Stop it going below zero: in Subtract, change `--count;` to `if (count > 0) --count;`.
3. A new "Double" button that doubles: add `Button("Double").onClick([&count, show]() mutable { count *= 2; show(); })`
   inside the `HStack`, between `plus` and `reset`.
4. Change `TextStyle::LargeTitle` to `TextStyle::Title2` and watch the number shrink.

## 8. If something fails

Failures come in two kinds: [compile errors](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20using%20Linux%20%28Arch%20or%20Debian%29.%20Explain%20what%20%22compile%20error%22%20is%2C%20what%20it%20is%20for%20when%20programming%20and%20how%20it%20is%20used%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[compile-error|compile errors]]--> (the compiler refuses to build the program and tells you the line) and [runtime errors](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22runtime%20error%22%20mean%3F%20Explain%20it%20in%20plain%20words%2C%20with%20an%20analogy%20and%20a%20short%20example. "Explain it with Google's AI (AI Mode)")<!--[[runtime-error|runtime errors]]--> (the program starts but something goes wrong while it runs). Always start with the **first** error message: the ones after it are usually consequences of it.

* **`no match for call to '(const main()::<lambda()>) ()'`**: you forgot `mutable` on a lambda that calls `show()` or
  `setText`. Add `mutable` right after `()`.
* **The app closes halfway or acts strangely when you press**: did you capture by reference (`&`) a variable that no
  longer exists when the press happens? Here `count` lives inside `main`, which keeps running during `run()`, so it is
  safe; for variables that disappear sooner, capture **by copy**.
* **You press and nothing happens**: did you change `count` but forget to call `show()`? The data changed, but nobody
  updated the text.
* **`'Lable' was not declared`** and other typos: see [Tutorial 1](01-hello-world.md#8-if-something-fails).

## 9. What you have learned

* State is a variable; the screen only shows it.
* A callback is a function you hand over so it runs when an event happens.
* A lambda with a capture is the short way to write a callback that needs data from outside.
* Handles (`Label`, `Button`...) copy cheaply and keep pointing to the same widget.

[Concepts: state and events](../concepts/03-state-and-events.md) looks at it more calmly.

[Index](../README.md) | Previous: [Tutorial 1](01-hello-world.md) | Next: [Tutorial 3: To-do list](03-todo-list.md)
