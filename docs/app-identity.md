# App identity

> Reference page. New to programming? Start with the [beginner path](en/README.md) (English) or the [ruta para principiantes](es/README.md) (español); every technical word links to the [glossary](en/glossary.md).

Every app has one [reverse-DNS](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22reverse-DNS%20naming%22%20mean%3F%20Explain%20it%20in%20plain%20words%2C%20with%20an%20analogy%20and%20a%20short%20example. "Explain it with Google's AI (AI Mode)")<!--[[reverse-dns|reverse-DNS]]--> **[app id](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22app%20id%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[app-id|app id]]-->**, for example `es.example.Notes`. Choose a domain you control; Pulsar OS's own
apps use `es.inled.pulsar.*`. The id is used for:

* the [Wayland](https://www.google.com/search?udm=50&q=I%27m%20not%20an%20expert%3A%20what%20is%20%22Wayland%22%20in%20the%20world%20of%20desktop%20applications%20and%20graphics%3F%20Tell%20me%20with%20a%20simple%20analogy. "Explain it with Google's AI (AI Mode)")<!--[[wayland|Wayland]]--> `app_id` / X11 class (`uikit::App(name, UIKIT_DESKTOP_ID)`), which is how the shell matches a window to its
  dock icon, task switcher entry and notifications;
* the desktop entry `data/<id>.desktop`, which **must** carry `StartupWMClass=<id>`;
* the icon `data/<id>.svg`, installed as `<id>` in the hicolor theme.

## `uikit_app()`

```cmake
uikit_app(notes ID es.example.Notes SOURCES main.cpp window.cpp)
```

Signature: `uikit_app(<binary> ID <app id> SOURCES <files…> [NO_ICON] [DESKTOP_FILE <name>] [ICON_NAME <name>])`.

* Builds `<binary>` against `uikit::uikit`, defines `UIKIT_DESKTOP_ID="<id>"` for your sources, installs the binary to
  `bin/`, `data/<id>.desktop` to `share/applications/` and `data/<id>.svg` to `share/icons/hicolor/scalable/apps/`.
* `DESKTOP_FILE <name>` installs the entry under another file name (`notes.desktop`) so existing launcher pins keep
  working; the entry still needs `StartupWMClass=<id>`.
* `ICON_NAME <name>` installs the [SVG](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22SVG%22%20is%20on%20the%20Linux%20desktop%20and%20in%20graphical%20applications%2C%20with%20an%20everyday%20analogy%20and%20no%20jargon. "Explain it with Google's AI (AI Mode)")<!--[[svg|SVG]]--> a second time under that icon name.
* `NO_ICON` skips the icon install (the entry then names a theme icon, e.g. `Icon=accessories-calculator`).

## The `.desktop` file

```ini
[Desktop Entry]
Type=Application
Name=Notes
Name[es]=Notas
Comment=Write and organise notes
Exec=notes
Icon=es.example.Notes
StartupWMClass=es.example.Notes
Terminal=false
StartupNotify=true
Categories=Utility;TextEditor;
```

Without `StartupWMClass` (or with a different value) the dock shows a generic icon and groups the window under
the wrong entry. In code, pass the same string: `App app("notes", UIKIT_DESKTOP_ID);`. If you build without
`uikit_app()`, write the id literally: `App app("notes", "es.example.Notes");`.

Pulsar app ids: `es.inled.pulsar.{Calculator,Finder,Settings,SystemMonitor,VideoPlayer}`; the PulsarUI runtime keeps
`os.pulsar.PulsarUI`.

## The icon

A square SVG, the artwork the system draws in the dock (rounded square, macOS style, around 1024 units or a
`viewBox` you like). Keep detail readable at 32 px. Do not rely on `Icon=` pointing at a theme name unless every
theme you target provides it.
