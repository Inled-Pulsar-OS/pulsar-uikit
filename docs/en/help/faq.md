# Frequently asked questions and common errors

**What you get from this page:** quick answers to the most common stumbles, and where to turn if you do not find yours.

[Index](../README.md)

The code fragments on this page are loose pieces to illustrate, not complete programs. The complete programs (which really are built and run in every check) are in the [tutorials](../tutorials/01-hello-world.md).

## Installing and building

### CMake says it cannot find uikit (`Could not find a package configuration file provided by "uikit"`)

uikit's [CMake package](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20using%20Linux%20%28Arch%20or%20Debian%29.%20Explain%20what%20%22find_package%22%20is%2C%20what%20it%20is%20for%20when%20programming%20and%20how%20it%20is%20used%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[find-package|CMake package]]--> is not where CMake is looking. Check that `/usr/lib/cmake/uikit` exists (package install). If you installed into a folder of your own, give CMake the path: `cmake -S . -B build -DCMAKE_PREFIX_PATH=$HOME/uikit-local`. Full message explained in [Your first app](../start/first-app.md#1-cmake-cannot-find-uikit).

### `undefined reference to uikit::...` at the end of the build

It is a [linker error](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22linker%20error%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[linker-error|linker error]]-->: your program has not been joined with the library. Add `target_link_libraries(your_program PRIVATE uikit::uikit)` to `CMakeLists.txt`. If the error mentions `MediaPlayer`, `AudioOutput` or video, you also need the media library: `target_link_libraries(your_program PRIVATE uikit::uikit uikit::media)` (see [Media](../../media.md)).

### I changed `CMakeLists.txt` and nothing changed

Run the configuration again (`cmake -S . -B build -G Ninja`) and then `cmake --build build`. If something stays odd, delete the `build` folder and start from scratch: it is safe, it can be regenerated.

### `fatal error: uikit/uikit.hpp: No such file or directory`

The compiler cannot find the headers. With CMake and `target_link_libraries(... uikit::uikit)` it fixes itself; if you compile by hand with `g++` you will have to pass `-I` with the headers folder.

## Running

### No window opens / `SDL video initialization failed`

A graphical program needs a screen to draw on. Over SSH, in a container or in a virtual machine without a desktop there is none. Run it in a desktop session. To test without opening real windows (tests, screenshots, continuous integration) there is the [screenshot](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22screenshot%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[screenshot|screenshot]]--> mode inside a virtual graphics server ([Xvfb](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22Xvfb%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[xvfb|Xvfb]]-->); look at `docs/tutorials/check.sh` as a complete example.

### Wayland or X11? I want to choose

uikit uses SDL3, which chooses by itself. To force it: `SDL_VIDEO_DRIVER=wayland ./my_app` or `SDL_VIDEO_DRIVER=x11 ./my_app`. [Wayland](https://www.google.com/search?udm=50&q=I%27m%20not%20an%20expert%3A%20what%20is%20%22Wayland%22%20in%20the%20world%20of%20desktop%20applications%20and%20graphics%3F%20Tell%20me%20with%20a%20simple%20analogy. "Explain it with Google's AI (AI Mode)")<!--[[wayland|Wayland]]--> and [X11](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22X11%22%20is%20on%20the%20Linux%20desktop%20and%20in%20graphical%20applications%2C%20with%20an%20everyday%20analogy%20and%20no%20jargon. "Explain it with Google's AI (AI Mode)")<!--[[x11|X11]]--> are the two systems Linux uses to show windows. An [environment variable](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20using%20Linux%20%28Arch%20or%20Debian%29.%20Explain%20what%20%22environment%20variable%22%20is%2C%20what%20it%20is%20for%20when%20programming%20and%20how%20it%20is%20used%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[environment-variable|environment variable]]--> placed in front of the command applies only to that run. All the ones uikit reads are in [Environment variables](../../environment.md).

### In a virtual machine or without a GPU the glass looks blurry, slow or has no effect

Without a graphics card the processor does the drawing ("software rendering") and the [glass](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22Liquid%20Glass%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[liquid-glass|glass]]--> and [blur](https://www.google.com/search?udm=50&q=I%27m%20not%20an%20expert%3A%20what%20is%20%22blur%22%20in%20the%20world%20of%20desktop%20applications%20and%20graphics%3F%20Tell%20me%20with%20a%20simple%20analogy. "Explain it with Google's AI (AI Mode)")<!--[[blur|blur]]--> effects are expensive. You can ask for a flat look: `UIKIT_LIQUID_GLASS=off` or `UIKIT_NO_TRANSPARENCY=1`. To force the [OpenGL](https://www.google.com/search?udm=50&q=I%27m%20not%20an%20expert%3A%20what%20is%20%22OpenGL%22%20in%20the%20world%20of%20desktop%20applications%20and%20graphics%3F%20Tell%20me%20with%20a%20simple%20analogy. "Explain it with Google's AI (AI Mode)")<!--[[opengl|OpenGL]]--> [renderer](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22renderer%22%20is%20on%20the%20Linux%20desktop%20and%20in%20graphical%20applications%2C%20with%20an%20everyday%20analogy%20and%20no%20jargon. "Explain it with Google's AI (AI Mode)")<!--[[renderer|renderer]]-->: `UIKIT_RENDERER=opengl`. All of this is for that run only; your app does not need to change.

### My app stutters with the elastic effects

The [jelly](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22jelly%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[jelly|jelly]]--> effect can be turned off with `UIKIT_JELLY=off` or `.jelly(false)` on a widget. And it respects the desktop's "reduce motion" setting: [Jelly](../concepts/07-jelly.md).

## Code

### I changed the text and the window does not update

When you write `Label("Hello")` directly inside `setContent(...)`, the window keeps the widget but you keep no way to touch it afterwards. To change it you need to keep its [handle](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22handle%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[handle|handle]]--> in a variable and call `setText` on it:

```cpp
auto title = Label("Hello");        // keep the handle
window.setContent(VStack({title}));
title.setText("Goodbye");           // later, inside a callback
```

### My program closes abruptly when I press a button ([segfault](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20complete%20beginner%20what%20%22segfault%22%20is%20in%20C%2B%2B%20programming%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[segfault|segfault]]-->!)

Almost always it is a **capture by reference that no longer exists**. A [lambda](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22lambda%22%20mean%20in%20C%2B%2B%3F%20Explain%20it%20step%20by%20step%2C%20with%20a%20real-life%20analogy%20and%20a%20short%20code%20example. "Explain it with Google's AI (AI Mode)")<!--[[lambda|lambda]]--> can "capture" variables from outside: `[&]` captures them by [reference](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20complete%20beginner%20what%20%22reference%22%20is%20in%20C%2B%2B%20programming%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[reference|reference]]--> (the original), `[=]` by copy. If the original variable disappears before the [callback](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22callback%22%20mean%3F%20Explain%20it%20in%20plain%20words%2C%20with%20an%20analogy%20and%20a%20short%20example. "Explain it with Google's AI (AI Mode)")<!--[[callback|callback]]--> is called, the reference points at nothing:

```cpp
void build(Window& w) {
    int counter = 0;                                  // lives only while build() runs
    auto b = Button("+1").onClick([&] { ++counter; });    // BAD: [&] keeps a reference to 'counter'
    w.setContent(b);
}                                                     // counter disappears here; the click will happen later
```

Fixes: declare the variable where it lives as long as the app (in `main`, before `app.run()`), or use a copy of a `std::shared_ptr` (shared ownership: the variable lives while any callback holds it). Widgets, on the other hand, can be captured by copy without any problem: `[label]`. More in [State and events](../concepts/03-state-and-events.md).

### My app hangs or fails when I use a [thread](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22thread%22%20is%20in%20computing%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[thread|thread]]-->

Everything in uikit has to happen on the [UI thread](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22UI%20thread%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[ui-thread|UI thread]]-->. From another thread the only safe call is [App::post](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22post%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[post|App::post]]-->, which asks the UI thread to run your function:

```cpp
std::thread([&app, label] {
    std::string result = slowCalculation();                       // on the helper thread
    app.post([label, result] { label.setText(result); });         // back on the UI thread
}).detach();
```

Explained step by step in [The UI thread](../concepts/04-ui-thread.md).

### A long text does not break into several lines (or sticks out of the window)

Text breaks at the width its container offers. Inside a stack it needs a width: `.fillWidth()` or `.width(300)`. To limit the lines: `.lineLimit(2)`. See [Layout](../concepts/02-layout.md).

### My text is not translated (or is translated when it should not be)

Literal texts (`Label("Save")`) are looked up in the translation [catalogues](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22translation%20catalogue%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[catalogue|catalogues]]-->. If it is data (a file name, a number, what the user typed) mark it `.verbatim()` so it is never translated. To try a language without changing the system: `UIKIT_LANGUAGE=es ./my_app`. See [Translations](../concepts/09-translations.md).

### It builds but the window is empty or the size is odd

Check that you called `window.setContent(...)` and that the size in `createWindow` is in **points** (not pixels; on a high-density screen the program scales them by itself).

## Where to ask for help

This is what really exists, with nothing invented:

* **This documentation**: the [glossary](../glossary.md) for the strange words, the [tutorials](../tutorials/01-hello-world.md) and the [reference](../../README.md).
* **The examples**: `docs/examples/` and `docs/tutorials/code/` are complete programs that work.
* **The project's repository on GitHub**, `Inled-Pulsar-OS/pulsar-uikit`: that is where *issues* ([bug reports or requests](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22issue%22%20mean%3F%20Explain%20it%20in%20plain%20words%2C%20with%20an%20analogy%20and%20a%20short%20example. "Explain it with Google's AI (AI Mode)")<!--[[issue|bug reports or requests]]-->) are opened. Today it is a **private** repository, so only people with access can see it.
* **Contact for the maintainers**: the `pulsar-uikit` package is maintained by Jaime, `info@inled.es` (it appears in the `Maintainer` field of the `DEBIAN/control` file), and the project lives at `inled.es`.

We found no forum, chat or mailing list in the repository, so we do not send you to any. If you ask for help, help whoever answers: say what you want to achieve, copy the **complete** error message and the smallest piece of code that causes it, and say your system (Pulsar OS, Arch, Debian...) and the uikit version (`pacman -Q pulsar-uikit`).
