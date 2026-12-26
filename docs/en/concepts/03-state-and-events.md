# State and events

**What you will understand:** how an app "finds out" what the user does and how what you see changes.

## State: what the app remembers

[State](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22state%22%20mean%3F%20Explain%20it%20in%20plain%20words%2C%20with%20an%20analogy%20and%20a%20short%20example. "Explain it with Google's AI (AI Mode)")<!--[[state|State]]--> is your app's memory: how many times something was clicked, what text is typed, whether a switch is on. In uikit **state is simply an ordinary C++ [variable](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22variable%22%20mean%20in%20C%2B%2B%3F%20Explain%20it%20step%20by%20step%2C%20with%20a%20real-life%20analogy%20and%20a%20short%20code%20example. "Explain it with Google's AI (AI Mode)")<!--[[variable|variable]]-->**: `int count = 0;`. There is no magic. Widgets only *show* the state; if the variable changes, it is up to you to tell the widget to update (with `setText`, `setValue`...).

## Event: something happens

An [event](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22event%22%20mean%3F%20Explain%20it%20in%20plain%20words%2C%20with%20an%20analogy%20and%20a%20short%20example. "Explain it with Google's AI (AI Mode)")<!--[[event|event]]--> is "something just happened": the user clicked a button, moved the mouse, typed a letter, pressed a key. The app cannot know when it will happen, so it behaves like a hotel receptionist: it waits and, when someone arrives, it helps them.

That "waiting" is the [event loop](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22event%20loop%22%20is%20in%20computing%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[event-loop|event loop]]-->: the `app.run()` at the end of your `main`. It does this over and over until the last window closes:

```
        ┌──────────────────────────────┐
        ▼                              │
  wait for an event ──► whose turn is it? ──► run its response
  (click, key, mouse)    (button, field...)     (your callback)
```

## Callback: "call me when it happens"

How do you tell a button what to do when it is clicked? You leave it a function to call: that is a [callback](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22callback%22%20mean%3F%20Explain%20it%20in%20plain%20words%2C%20with%20an%20analogy%20and%20a%20short%20example. "Explain it with Google's AI (AI Mode)")<!--[[callback|callback]]-->. It is like leaving someone your phone number: "call me when the parcel arrives".

In C++ that function is usually a [lambda](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22lambda%22%20mean%20in%20C%2B%2B%3F%20Explain%20it%20step%20by%20step%2C%20with%20a%20real-life%20analogy%20and%20a%20short%20code%20example. "Explain it with Google's AI (AI Mode)")<!--[[lambda|lambda]]-->: a small nameless function written on the spot, looking like `[capture](parameters) { body }`. The square brackets at the start say which outside variables the function may use: that is the [capture](https://www.google.com/search?udm=50&q=I%20want%20to%20learn%20C%2B%2B%20from%20scratch%3A%20what%20is%20%22capture%22%2C%20what%20is%20it%20for%3F%20Show%20me%20a%20minimal%20example%20explained%20line%20by%20line. "Explain it with Google's AI (AI Mode)")<!--[[capture|capture]]-->. `[&count]` = "use the original `count` variable" and `[title]` = "use a copy of this handle" (cheap, remember: it is a remote control).

## The code

<!-- example: docs/tutorials/code/c03-events.cpp -->
```cpp
#include <uikit/uikit.hpp>
#include <string>
using namespace uikit;

int main() {
    App app("concept-events", "es.example.ConceptEvents");
    auto& window = app.createWindow({.title = "State and events", .width = 460, .height = 300});

    // STATE: a normal variable. The widgets only display it.
    int count = 0;
    auto shown = Label("Count: 0").font(TextStyle::Title2).verbatim();
    auto log = Label("Nothing has happened yet").secondary().verbatim();

    // This function (the "recipe") puts the state on screen. We will call it from several events.
    auto refresh = [&count, shown] { shown.node()->setText("Count: " + std::to_string(count)); };

    // EVENT 1: a click on the button. The callback runs every time it happens.
    auto plus = Button("+1").style(ButtonStyle::Prominent).onClick([&count, refresh, log] {
        ++count;
        refresh();
        log.node()->setText("You clicked the button");
    });

    // EVENT 2: typing in a text field.
    auto field = TextField("Type here").onChange([log](const std::string& text) {
        log.node()->setText("You typed: " + text);
    });

    // EVENT 3: a key combination for the whole window (Ctrl+K). Returning true = "I handled it".
    window.onKey([&count, refresh, log](const KeyEvent& e) {
        if (e.primary() && e.key == Key::K) {
            count += 10;
            refresh();
            log.node()->setText("You pressed Ctrl+K");
            return true;
        }
        return false;
    });

    window.setContent(VStack({shown, plus, field, log, Label("Tip: press Ctrl+K").tertiary()}).spacing(12).padding(24));
    return app.run();
}
```

![The program's window: a counter, a +1 button, a text field and a log line](../../images/tutorials/c03-events.png)

What happens, step by step:

1. `count` is the state. `refresh` is a "recipe" that puts it on screen.
2. You press **+1**: the event loop sees the click, finds the button under the mouse and runs its callback. It adds 1, calls `refresh()` and changes the log line.
3. You type in the text field: every letter triggers `onChange`, which receives the whole text so far.
4. You press **Ctrl+K**: the keyboard event goes to no button, it goes to the window (`window.onKey`). You return `true` if you used it and `false` if it was not for you.

## Other events that exist

* [Pointer events](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22pointer%20event%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[pointer-event|Pointer events]]-->: mouse or trackpad (press, release, move, wheel). They go to the widget **under** the pointer.
* [Keyboard events](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22keyboard%20event%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[keyboard-event|Keyboard events]]-->: they go to the widget that has the [focus](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22focus%22%20is%20in%20computing%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[focus|focus]]--> (the one that is "selected"; Tab moves between them). If none uses them they reach the window: that is how [shortcuts](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22keyboard%20shortcut%22%20mean%3F%20Explain%20it%20in%20plain%20words%2C%20with%20an%20analogy%20and%20a%20short%20example. "Explain it with Google's AI (AI Mode)")<!--[[shortcut|shortcuts]]--> are made.
* [Text input](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22text%20input%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[text-input|Text input]]-->: what you type (with accents, on-screen keyboards, input methods...) reaches the focused field.
* [cursor](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22cursor%22%20is%20in%20computing%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[cursor|cursor]]-->: the pointer's shape (arrow, hand, I-beam) is chosen by each widget.

`e.primary()` means "the main shortcut key": Ctrl on Linux.

## Reference

[Events and input](../../events.md), [Windows and the App](../../windows.md).

## Try changing

* Change the shortcut to **Ctrl+Shift+K**: `e.primary() && e.shift() && e.key == Key::K`.
* Add a "-1" button that subtracts: `Button("-1").onClick([&count, refresh] { --count; refresh(); })` and place it with `HStack({plus, minus})`.

(Both tested: they compile and start.)

---
[Previous: layout](02-layout.md) · [Index](../README.md) · Next: [The UI thread](04-ui-thread.md)
