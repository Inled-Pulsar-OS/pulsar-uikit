# uikit documentation

uikit is the UI toolkit of Pulsar OS: a C++20 library (`libuikit`) that draws every Pulsar application with the
Liquid Glass look. Applications link the shared library; none of them carries its own copy.

## Learn it (for beginners)

You do not need to know anything about programming interfaces. The learning path assumes nothing, explains every word
(each technical term links to a [glossary](en/glossary.md) entry and to a ready-made question for Google AI Mode) and
every program in it is compiled and run by [`tutorials/check.sh`](tutorials/check.sh).

| | English | Español |
|---|---|---|
| Index | [Beginner path](en/README.md) | [Ruta para principiantes](es/README.md) |
| Start | [What is uikit](en/start/what-is-uikit.md), [install](en/start/install.md), [first app](en/start/first-app.md) | [Qué es uikit](es/empieza/que-es-uikit.md), [instalar](es/empieza/instalar.md), [primera app](es/empieza/primera-app.md) |
| Build 8 small apps | [Tutorials](en/tutorials/01-hello-world.md) | [Tutoriales](es/tutoriales/01-hola-mundo.md) |
| Ideas explained | [Concepts](en/concepts/01-widget-tree.md) | [Conceptos](es/conceptos/01-arbol-de-widgets.md) |
| Python and Rust | [Python](en/other-languages/python.md), [Rust](en/other-languages/rust.md) | [Python](es/otros-lenguajes/python.md), [Rust](es/otros-lenguajes/rust.md) |
| Looks and help | [Gallery](en/gallery.md), [FAQ](en/help/faq.md), [Glossary](en/glossary.md) | [Galería](es/galeria.md), [Preguntas frecuentes](es/ayuda/preguntas-frecuentes.md), [Glosario](es/glosario.md) |

Maintainers: [how the learning path is kept true](tutorials/README.md) (`tutorials/check.sh`, `tools/docs_glossary.py`).

## Reference (technical, English)

This part is for people who already write apps with it. Every code sample in these pages is a real program in
[`examples/`](examples/) that is compiled and run by [`examples/check.sh`](examples/check.sh).

> New to this? Read the [beginner path](en/README.md) first. Otherwise: [Getting started](getting-started.md), then
> [Concepts](concepts.md), then copy [`../templates/hello-app`](../templates/hello-app) and start changing it.

## Guides

| Page | What it covers |
|---|---|
| [Getting started](getting-started.md) | Install, build and run Hello World, the project layout, testing headless |
| [Concepts](concepts.md) | Retained widget tree, handles and `Element`, the UI thread, ownership rules |
| [Layout](layout.md) | Stacks, spacers, sizing, flex, the modifier API every widget has |
| [Windows and the App](windows.md) | `App`, `Window`, `WindowOptions`, dialogs, file pickers, settings, shortcuts |
| [Events and input](events.md) | Pointer, keyboard, scroll, text input, focus, cursors, drag and drop |
| [Theme, colours and fonts](theming.md) | `Theme`, light/dark, accent colour, type scale, custom fonts |
| [Animation](animation.md) | `Animated<T>`, transitions, curves |
| [Jelly](jelly.md) | Elastic controls: per-widget and global switches, intensity, reduce motion, writing your own |
| [Custom drawing and widgets](drawing.md) | `Canvas`, `Painter`, writing your own `Widget` |
| [Liquid Glass](liquid-glass.md) | Materials, the lens model, switching glass on and off |
| [Icons](icons.md) | Built-in Ionicons icons, application icons, themed icons |
| [Media](media.md) | `AudioOutput`, `VideoTexture`, `MediaPlayer` |
| [Translating your app](translating.md) | gettext catalogues, `i18n::tr`, plurals, how widgets translate by themselves |
| [App identity](app-identity.md) | App id, `.desktop` file and icon: how the dock recognises your app |
| [Packaging](packaging.md) | `uikit_app()`, a PKGBUILD and a Debian `control` for an app, SONAME rules |
| [Environment variables](environment.md) | `UIKIT_*` switches for debugging, screenshots, language |
| [Shared services](services.md) | JSON reader, application icons, media player, gettext translations |
| [Components](components/README.md) | Every widget: header, builder API, enums, a working example |
| [Other languages](bindings/README.md) | The stable C API and the Python and Rust bindings, ABI policy, coverage |

## Reference at a glance

* One include: `#include <uikit/uikit.hpp>` (media and the individual app-icon/JSON headers are separate, see
  [services](services.md)). Everything lives in `namespace uikit`.
* One link target: `uikit::uikit` (and `uikit::media` for `MediaPlayer`), found with `find_package(uikit REQUIRED)`.
* Coordinates are **points**, not pixels; the library scales for HiDPI.
* Widgets are built with value-like **handles** (`Label`, `Button`, `VStack`…) that share ownership of the node
  they create; handles are cheap to copy into callbacks.
* Everything runs on **one UI thread**. `App::post()` is the only call that is safe from other threads.

Run `uikit-gallery` (built with `-DUIKIT_BUILD_APPS=ON`) to see every component live: a page per component with an
interactive demo, its variants, a plain-language "when to use it" and the C++ snippet (copyable; each snippet is compiled
by the tests). Headless: `uikit-gallery --page button --screenshot button.png [--appearance dark] [--bare]`;
`tools/gallery-screenshots.sh` regenerates `docs/images/components/*.png` in a private Xvfb. The snippets live in
`applications/component_gallery/snippets/`.

## Licence

pulsar-uikit and this documentation are licensed under **[MIT-INLED](https://license.inled.es)** (see
[`../LICENSE`](../LICENSE) and [`../NOTICE`](../NOTICE)): keep the copyright notice and attribute the authors, and note
that works derived from it must also be MIT-INLED. The toolkit started as a fork of Forma / Mayonnaise (GPL-3.0; text in
[`../LICENSES/GPL-3.0.txt`](../LICENSES/GPL-3.0.txt)), see `NOTICE`. The built-in icons are [Ionicons](https://ionic.io/ionicons)
(MIT licence): keep the notice in `NOTICE` and `third_party/ionicons/LICENSE` when you redistribute.
