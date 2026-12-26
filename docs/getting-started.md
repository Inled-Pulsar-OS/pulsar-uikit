# Getting started

> Reference page. New to programming? Start with the [beginner path](en/README.md) (English) or the [ruta para principiantes](es/README.md) (español); every technical word links to the [glossary](en/glossary.md).

## 1. Install

On Pulsar OS the toolkit is already installed (`pulsar-uikit`). On another Arch or Debian system, install it from the
Pulsar OS repository (`apt.inled.es`):

* Arch: add this block to `/etc/pacman.conf`
  ```
  [inled]
  SigLevel = PackageRequired
  Server = https://apt.inled.es/arch/stable/$arch
  ```
  import and sign the key (`curl -s https://apt.inled.es/archive.key | sudo pacman-key -a -`, then
  `sudo pacman-key --lsign-key 89F828A9675B63CD0077CE9965AA57CF36E2018F`), and run `sudo pacman -Syu pulsar-uikit`.
* Debian: install the key and the source (`wget -qO- https://apt.inled.es/archive.key | gpg --dearmor | sudo tee
  /usr/share/keyrings/inled-archive-keyring.gpg >/dev/null`; then the line
  `deb [signed-by=/usr/share/keyrings/inled-archive-keyring.gpg] https://apt.inled.es stable main` in
  `/etc/apt/sources.list.d/inled.list`), `sudo apt update`, `sudo apt install pulsar-uikit`.

(The current instructions are always on <https://apt.inled.es>.)

The same package carries the headers (`/usr/include/uikit`), the library (`libuikit.so.0`, `libuikit_media.so.0`) and
the [CMake](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22CMake%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[cmake|CMake]]--> package (`/usr/lib/cmake/uikit`), so there is no separate `-dev` package. To build the package yourself
instead, see [packaging.md](packaging.md).

You also need a C++20 compiler, CMake ≥ 3.21 and [Ninja](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22Ninja%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[ninja|Ninja]]--> (or make).

## 2. Hello World

```cpp
// main.cpp
#include <uikit/uikit.hpp>
using namespace uikit;

int main() {
    App app("hello", UIKIT_DESKTOP_ID);
    auto& window = app.createWindow({.title = "Hello", .width = 360, .height = 200});
    window.setContent(VStack({Label("Hello, Pulsar").font(TextStyle::Title1),
                              Button("Click me").style(ButtonStyle::Prominent).onClick([] {})})
                          .spacing(12)
                          .padding(24));
    return app.run();
}
```

```cmake
# CMakeLists.txt
cmake_minimum_required(VERSION 3.21)
project(hello CXX)
find_package(uikit REQUIRED)
uikit_app(hello ID es.example.Hello SOURCES main.cpp)   # also install data/es.example.Hello.desktop and .svg
```

`uikit_app()` links `uikit::uikit`, defines `UIKIT_DESKTOP_ID` (the [app id](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22app%20id%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[app-id|app id]]--> string), and installs the binary, the
desktop entry and the icon. Both files must exist next to the `CMakeLists.txt`:

```
hello/
├── CMakeLists.txt
├── main.cpp
└── data/
    ├── es.example.Hello.desktop   # must contain StartupWMClass=es.example.Hello
    └── es.example.Hello.svg
```

A complete, working copy of this project is in [`../templates/hello-app`](../templates/hello-app).

```sh
cmake -S . -B build -G Ninja
cmake --build build
./build/hello
```

For video or audio add `uikit::media`: `target_link_libraries(myapp PRIVATE uikit::media)` ([FFmpeg](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20using%20Linux%20%28Arch%20or%20Debian%29.%20Explain%20what%20%22FFmpeg%22%20is%2C%20what%20it%20is%20for%20when%20programming%20and%20how%20it%20is%20used%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[ffmpeg|FFmpeg]]-->-based
`uikit::MediaPlayer`, see [media](media.md)). Without `uikit_app()` you only need
`find_package(uikit REQUIRED)` and `target_link_libraries(myapp PRIVATE uikit::uikit)`; then pass the app id to
`App` yourself.

## 3. The shape of every app

1. Create **one** `App` (the name picks the settings directory `~/.config/uikit/<name>/`; the second argument is the
   [reverse-DNS](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22reverse-DNS%20naming%22%20mean%3F%20Explain%20it%20in%20plain%20words%2C%20with%20an%20analogy%20and%20a%20short%20example. "Explain it with Google's AI (AI Mode)")<!--[[reverse-dns|reverse-DNS]]--> app id, see [app identity](app-identity.md)).
2. `app.createWindow({...})` returns a `Window&`. Describe the content as a tree of [handles](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22handle%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[handle|handles]]--> and give it to
   `window.setContent(...)`.
3. `return app.run();` runs the [event loop](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22event%20loop%22%20is%20in%20computing%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[event-loop|event loop]]--> until the last window closes.

State is plain C++: keep it in variables captured by the [callbacks](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22callback%22%20mean%3F%20Explain%20it%20in%20plain%20words%2C%20with%20an%20analogy%20and%20a%20short%20example. "Explain it with Google's AI (AI Mode)")<!--[[callback|callbacks]]--> (`[=]` copies of handles are the idiom) and
update [widgets](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22widget%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[widget|widgets]]--> from callbacks (`label.node()->setText(...)`). See [concepts](concepts.md).

## 4. Try it without touching your desktop (headless)

Any uikit program can render its first window to a PNG and quit. Run it in a private [compositor](https://www.google.com/search?udm=50&q=I%27m%20not%20an%20expert%3A%20what%20is%20%22compositor%22%20in%20the%20world%20of%20desktop%20applications%20and%20graphics%3F%20Tell%20me%20with%20a%20simple%20analogy. "Explain it with Google's AI (AI Mode)")<!--[[compositor|compositor]]--> so nothing opens
on your real desktop:

```sh
mkdir -p /tmp/uik/home /tmp/uik/run && chmod 700 /tmp/uik/run
env -i HOME=/tmp/uik/home XDG_RUNTIME_DIR=/tmp/uik/run PATH=/usr/bin LANG=C.UTF-8 \
    GSETTINGS_BACKEND=keyfile UIKIT_SCREENSHOT=/tmp/uik/hello.png UIKIT_SCREENSHOT_FRAMES=8 \
    dbus-run-session -- mutter --headless --wayland --no-x11 --virtual-monitor 1280x800 -- ./build/hello
```

`UIKIT_APPEARANCE=light|dark`, `UIKIT_SCALE=2` and `UIKIT_LANGUAGE=es` change what is rendered; see
[environment variables](environment.md). The script [`examples/check.sh`](examples/check.sh) does exactly this for
every example of this documentation.

## 5. Where next

* Lay things out: [layout](layout.md). Look through the [components](components/README.md).
* Several windows, dialogs, file pickers, preferences: [windows](windows.md).
* Translate it: [translating](translating.md). Ship it: [packaging](packaging.md).
