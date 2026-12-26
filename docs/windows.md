# Windows and the App

> Reference page. New to programming? Start with the [beginner path](en/README.md) (English) or the [ruta para principiantes](es/README.md) (español); every technical word links to the [glossary](en/glossary.md).

Complete program: [`examples/windows.cpp`](examples/windows.cpp).

## `App`

`uikit::App` owns the [event loop](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22event%20loop%22%20is%20in%20computing%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[event-loop|event loop]]-->, the windows, the appearance and the app [settings](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22settings%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[settings|settings]]-->. Create exactly one, on the main
thread, before any [widget](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22widget%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[widget|widget]]-->.

```cpp
App app("notes", "es.example.Notes");   // name -> ~/.config/uikit/notes/ ; app id -> .desktop / dock icon
```

| Call | What it does |
|---|---|
| `App()` / `App(name, desktopId = {}, AppOptions = {})` | name defaults to the executable's; `desktopId` to the name |
| `createWindow(WindowOptions)` | returns `Window&` (valid until the window closes) |
| `run()` | runs until the last window closes or `quit(code)`; returns the exit code |
| `quit(code = 0)` | stops the loop |
| `setKeepAlive(true)` | keep running after the last window closes (resident/background apps) |
| `post(fn)` | run `fn` on the [UI thread](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22UI%20thread%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[ui-thread|UI thread]]-->; **[thread-safe](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22thread%22%20is%20in%20computing%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[thread|thread-safe]]-->** |
| `after(seconds, fn)` | run `fn` on the UI thread later |
| `openFiles(filters, multiple, done, parent)` / `openFolder(done, parent)` | native file dialogs, result delivered on the UI thread |
| `settings()` | persistent preferences, see below |
| `setAppearanceMode(System\|Light\|Dark)`, `appearance()`, `setAccentColor()`, `setAccentFollowsSystem()` | see [theming](theming.md) |
| `theme()` | the current `Theme` (also the free function `uikit::theme()`) |
| `App::current()` | the live app, from anywhere |

`AppOptions{.background = true}` keeps GPU and video services dormant until a window is needed (resident services).

## `Window` and `WindowOptions`

```cpp
auto& w = app.createWindow({.title = "Notes", .width = 900, .height = 640, .minWidth = 480, .minHeight = 320,
                            .autosaveName = "main"});
```

| Option | Meaning |
|---|---|
| `title`, `width`, `height` | points |
| `minWidth`, `minHeight`, `resizable` | sizing limits |
| `autosaveName` | remember size and maximised state under this name in the app settings and restore next launch |
| `initiallyHidden` | create it unmapped; call `show()` when ready |
| `dialog` | no title bar or traffic lights; rounded and clipped; you provide the buttons. Use for alerts and sheets. `cornerRadius` overrides the radius |
| `backgroundBlur`, `backgroundOpacity` | ask the [compositor](https://www.google.com/search?udm=50&q=I%27m%20not%20an%20expert%3A%20what%20is%20%22compositor%22%20in%20the%20world%20of%20desktop%20applications%20and%20graphics%3F%20Tell%20me%20with%20a%20simple%20analogy. "Explain it with Google's AI (AI Mode)")<!--[[compositor|compositor]]--> for real backdrop [blur](https://www.google.com/search?udm=50&q=I%27m%20not%20an%20expert%3A%20what%20is%20%22blur%22%20in%20the%20world%20of%20desktop%20applications%20and%20graphics%3F%20Tell%20me%20with%20a%20simple%20analogy. "Explain it with Google's AI (AI Mode)")<!--[[blur|blur]]--> ([Wayland](https://www.google.com/search?udm=50&q=I%27m%20not%20an%20expert%3A%20what%20is%20%22Wayland%22%20in%20the%20world%20of%20desktop%20applications%20and%20graphics%3F%20Tell%20me%20with%20a%20simple%20analogy. "Explain it with Google's AI (AI Mode)")<!--[[wayland|Wayland]]-->); opaque background where unsupported |
| `compositorFrame` | let the compositor's frame effect clip and shadow the window |

Window methods (`<uikit/window.hpp>`):

* Content: `setContent(Element)`, `setToolbar(Element)` (a `Toolbar` in the unified title bar), `setTitle(text)`,
  `setTitleVisible(false)` when the toolbar shows its own title.
* Size and state: `size()`, `setSize()`, `setMinimumSize()`, `setFullscreen(bool)`, `isFullscreen()`,
  `setChromeHidden(bool)` (fades the title bar for video), `hide()`, `show()`, `raise()`, `isVisible()`.
* Closing: `close()`; `onCloseRequested(fn → bool)` is asked when the user closes it (return `false` to keep it
  open, e.g. to ask about unsaved changes; `close()` itself is never vetoed); `onClosed(fn)` runs after.
* Input: `onKey(fn)` for shortcuts, `onFilesDropped(fn)`, `onFilesDroppedAt(fn)`; see [events](events.md).

Closing the last window ends `run()` unless `setKeepAlive(true)`.

## Dialogs

There is no modal-alert class. Make a second window with `.dialog = true`, put a `VStack` with your text and
`Button`s in it, and `close()` it from the buttons (see the example). File choosers are native:

```cpp
app.openFiles({{"Images", "png;jpg;jpeg"}, {"All files", "*"}}, /*multiple=*/true,
              [](std::vector<std::string> paths) { /* empty = cancelled; runs on the UI thread */ }, &window);
app.openFolder([](std::vector<std::string> paths) { /* … */ }, &window);
```

For context menus and pop-overs see [`Menu`/`Popover`](components/menu.md) and [`Popover`](components/popover.md).

## Settings

`app.settings()` is a small persistent key/value store at `~/.config/uikit/<name>/settings.conf`
(`$XDG_CONFIG_HOME` is honoured). Writes are batched and atomic.

```cpp
auto& s = app.settings();
bool hidden = s.getBool("showHidden");            // typed getters take a fallback
s.set("zoom", 1.25);                              // bool, int, double/float, string
s.set("lastFolder", std::string("/home/me/Docs"));
if (s.contains("welcomeShown")) { /* … */ }
s.remove("old-key");
```

The App stores the appearance mode, [accent colour](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22accent%20color%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[accent-color|accent colour]]--> and window sizes in the same file, so use your own key names
(for instance a prefix) and do not reuse `appearance`, `accent`, `window.*`. `settings().directory()` is a place
for other per-app files. For system-wide configuration use your own mechanism (files in `/etc` or GSettings).

## A document app skeleton

```cpp
App app("notes", "es.example.Notes");
auto& w = app.createWindow({.title = "Untitled", .autosaveName = "main"});
bool dirty = false;
w.setContent(/* … on change: dirty = true; w.setTitle("Untitled — edited"); */);
w.onCloseRequested([&] { return !dirty; });         // or show your own "Save changes?" dialog window and return false
w.onKey([&](const KeyEvent& e) { if (e.primary() && e.key == Key::S) { save(); dirty = false; return true; } return false; });
```
