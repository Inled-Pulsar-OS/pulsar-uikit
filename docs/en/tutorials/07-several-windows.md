# Tutorial 7: Several windows and dialogs

**What you will build:** an app with a main window that opens more windows, a confirmation dialog and the classic
question "Are you sure you want to close without saving?".

![A dialog window with the question Discard your changes? and the buttons Cancel and Discard](../../images/tutorials/07-windows-dialog.png)

## 1. Goal

A tiny notes app. You type in a field, the title warns that there are unsaved changes, and if you try to close the
window a dialog appears asking you to confirm. A button also opens extra windows.

## 2. New concepts

* A [window](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22window%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[window|window]]--> is a rectangle on the desktop that belongs to your app: it has a title bar, a size and content. An app can have
  many. `app.createWindow(...)` creates one and gives you back a **reference** ([reference](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20complete%20beginner%20what%20%22reference%22%20is%20in%20C%2B%2B%20programming%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[reference|reference]]-->, `Window&`: a second
  name for the same window, not a copy).
* A [dialog window](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22dialog%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[dialog|dialog window]]--> is a small window used to ask or warn about something. In uikit it is a normal window with
  `.dialog = true`: no title bar, rounded corners, and **you provide the buttons**.
* A window [event](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22event%22%20mean%3F%20Explain%20it%20in%20plain%20words%2C%20with%20an%20analogy%20and%20a%20short%20example. "Explain it with Google's AI (AI Mode)")<!--[[event|event]]-->: "the user tried to close it" (`onCloseRequested`) and "it has been closed" (`onClosed`).
* A [callback](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22callback%22%20mean%3F%20Explain%20it%20in%20plain%20words%2C%20with%20an%20analogy%20and%20a%20short%20example. "Explain it with Google's AI (AI Mode)")<!--[[callback|callback]]--> and a [lambda](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22lambda%22%20mean%20in%20C%2B%2B%3F%20Explain%20it%20step%20by%20step%2C%20with%20a%20real-life%20analogy%20and%20a%20short%20code%20example. "Explain it with Google's AI (AI Mode)")<!--[[lambda|lambda]]-->, again: they are the way to say "when X happens, do Y".
* [The event loop](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22event%20loop%22%20is%20in%20computing%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[event-loop|The event loop]]--> (`app.run()`): the program goes round and round waiting for things (clicks, keys...). It ends when the
  **last** window closes or when you call `app.quit()`.
* [state](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22state%22%20mean%3F%20Explain%20it%20in%20plain%20words%2C%20with%20an%20analogy%20and%20a%20short%20example. "Explain it with Google's AI (AI Mode)")<!--[[state|state]]-->: `unsaved` (are there unsaved changes?) is a variable that remembers something, as in tutorial 2.
* A [text field (TextField)](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22TextField%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[text-field|text field (TextField)]]--> is where the user types.

## 3. The complete code

The file is [`docs/tutorials/code/07-windows.cpp`](../../tutorials/code/07-windows.cpp).

<!-- example: docs/tutorials/code/07-windows.cpp -->
```cpp
#include <uikit/uikit.hpp>
using namespace uikit;

int main() {
    App app("tutorial-windows", "es.example.TutorialWindows");

    // The main window. autosaveName = "main" makes the app remember its size between runs.
    auto& mainWindow = app.createWindow({.title = "Notes", .width = 460, .height = 260, .autosaveName = "main"});

    bool unsaved = false;  // are there unsaved changes?
    int opened = 0;  // how many extra windows we have opened

    // A dialog window: no title bar, you provide the buttons. We pass the message and what to do when accepted.
    auto askDialog = [&app](std::string question, std::function<void()> onYes) {
        auto& d = app.createWindow({.title = "Question", .width = 320, .height = 120, .resizable = false, .dialog = true});
        d.setContent(VStack({Label(question).font(TextStyle::Headline).verbatim(),
                             HStack({Spacer(), Button("Cancel").onClick([&d] { d.close(); }),
                                     Button("Discard").style(ButtonStyle::Destructive).onClick([&d, onYes] {
                                         onYes();  // we do what was asked...
                                         d.close();  // ...and close the dialog (always last, the window is destroyed)
                                     })})
                                 .spacing(8)})
                         .spacing(16)
                         .padding(20));
    };

    // The note's text. Every time it changes we mark "unsaved" and say so in the title.
    auto note = TextField("Write something, then try to close the window").onChange([&](const std::string&) {
        unsaved = true;
        mainWindow.setTitle("Notes - edited");
    });

    mainWindow.setContent(
        VStack({note,
                HStack({Button("New window").onClick([&] {
                            // A normal window, with its title bar. It can be closed on its own.
                            auto& w = app.createWindow({.title = "Extra window " + std::to_string(++opened), .width = 300, .height = 160});
                            w.setContent(VStack({Label("I am another window").font(TextStyle::Headline),
                                                 Label("Close me; the app keeps running.").secondary()})
                                             .spacing(8)
                                             .padding(24));
                        }),
                        Button("Save").onClick([&] {
                            unsaved = false;
                            mainWindow.setTitle("Notes");
                        })})
                    .spacing(8)})
            .spacing(12)
            .padding(24));

    // Called when the user tries to close the window. Returning false = "do not close yet".
    mainWindow.onCloseRequested([&] {
        if (!unsaved) return true;
        askDialog("Discard your changes?", [&] {
            unsaved = false;
            mainWindow.close();  // close() itself is never vetoed
        });
        return false;
    });

    // When the main window has really closed, we end the app (even if extra windows remain).
    mainWindow.onClosed([&app] { app.quit(); });

    return app.run();
}
```

## 4. What it does, step by step

1. **Main window.** `createWindow({...})` with a title, width and height in points. `autosaveName = "main"` makes uikit
   remember the size you gave it and restore it the next time (it uses the settings from tutorial 5).
2. **Two state variables.** `unsaved` and `opened`. The callbacks read and change them (that is why `[&]`).
3. **`askDialog`.** A function that **makes** dialogs: it receives the question and what to do if you say yes. It creates a window with
   `.dialog = true`, puts a question and two buttons in it. "Cancel" only closes the dialog. "Discard" does what was asked and
   then closes the dialog.
4. **Order matters.** Inside the button we call `d.close()` **last**: closing the window destroys its buttons and with
   them the lambda that is running. After `close()` you must not touch anything of that window.
5. **The text field.** Every time it changes (`onChange`) we set `unsaved = true` and change the title with `setTitle`.
6. **"New window".** Creates another normal window with a message. It can be closed with no effect on the app.
7. **"Save".** Sets `unsaved = false` and removes "edited" from the title (we do not really save anything here; it is only the skeleton).
8. **`onCloseRequested`.** Called when the user presses the red button. If there are no changes it returns `true` ("close"). If
   there are, it opens the dialog and returns `false` ("**not yet**"). If you then pick "Discard", the dialog calls
   `mainWindow.close()`, which is **never** vetoed (so it does not loop).
9. **`onClosed`.** When the main window has really closed we call `app.quit()`. Without that line the app would stay alive as long as
   any extra window remained open.

> **Analogy.** An app is a house. Each window is a room with its own light. `app.run()` is "the house is open". It closes
> when the last light goes off... or when you say `quit()` and send everybody out.

## 5. Build and run

```sh
cmake -S . -B build -G Ninja
cmake --build build
./build/my-windows
```

with this `CMakeLists.txt` (like tutorial 5's, changing the name):

```cmake
cmake_minimum_required(VERSION 3.21)
project(my-windows CXX)

find_package(uikit REQUIRED)
add_executable(my-windows main.cpp)
target_link_libraries(my-windows PRIVATE uikit::uikit)
```

## 6. What you will see

At start-up, only the main window (an automatic screenshot saves the first window):

![The main window Notes with a text field and the buttons New window and Save](../../images/tutorials/07-windows.png)

Type something: the title becomes "Notes - edited". Press the red button: the dialog in the picture above appears. "Cancel"
takes you back to the note; "Discard" closes the window and ends the app. Press "Save" first and it closes without asking.

## 7. Try changing...

1. **A dialog with a title bar.** In `askDialog` change `.resizable = false, .dialog = true` to `.resizable = true, .dialog = false`.
   It is a normal window: compare how it looks.
2. **See the dialog at start-up.** Before `return app.run();` write `askDialog("Hello again?", [] {});`.
3. **Without `onClosed`.** Delete the `app.quit()` line. Open an extra window and close the main one: the app stays alive until
   you close them all. That is how "normal" apps work.
4. **A fixed-size window.** In the extra window add `.resizable = false` inside the braces of `createWindow`.
5. **Other text.** Change "Discard" to "Throw away".

(We really compiled the first four variants.)

## 8. If something fails

* **Your program closes abruptly when you press "Discard".** Check that `d.close()` is the **last** thing the button does.
* **The dialog does not appear and the window closes:** `onCloseRequested` always returns `true`. Check that you set `unsaved = true`.
* **"The app does not end when I close the main window":** `onClosed(... quit ...)` is missing and extra windows are open.
* **Error `use of deleted function 'uikit::Window::Window(const uikit::Window&)'`**: you wrote
  `auto mainWindow = ...` instead of `auto& mainWindow = ...`. Without the `&` you try to **copy** the window, and a `Window` cannot be
  copied. We reproduced it this way. Always use `auto&`.
* **A screenshot only shows the first window.** That is normal. To photograph another one, `UIKIT_SCREENSHOT_WINDOW=last` (see
  [environment variables](../../environment.md)).

## 9. What you have learned

* Each window is created with `createWindow`; a dialog is a window with `.dialog = true`.
* `onCloseRequested` can say "not yet"; a direct `close()` is not vetoed.
* `app.run()` ends when the last window closes, or with `quit()`.
* A callback can create new windows: the interface **reacts** to what happens.

← [Tutorial 6](06-player.md) · [Index](../README.md) · [Tutorial 8: theme, jelly and animation](08-theme-and-jelly.md) →
