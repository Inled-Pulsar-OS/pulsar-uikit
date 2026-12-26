# Environment variables

> Reference page. New to programming? Start with the [beginner path](en/README.md) (English) or the [ruta para principiantes](es/README.md) (español); every technical word links to the [glossary](en/glossary.md).

All of them are read at start-up (or on first use) by the library; none needs code in your app. Use them for tests,
screenshots and debugging.

## Look

| Variable | Effect |
|---|---|
| `UIKIT_APPEARANCE=light\|dark` | force the appearance for this process (not saved) |
| `UIKIT_SCALE=<0.25..8>` | UI scale factor (default: the [compositor](https://www.google.com/search?udm=50&q=I%27m%20not%20an%20expert%3A%20what%20is%20%22compositor%22%20in%20the%20world%20of%20desktop%20applications%20and%20graphics%3F%20Tell%20me%20with%20a%20simple%20analogy. "Explain it with Google's AI (AI Mode)")<!--[[compositor|compositor]]-->'s) |
| `UIKIT_NO_TRANSPARENCY=1` | every material becomes an opaque fill |
| `UIKIT_LIQUID_GLASS=auto\|on\|off\|1\|0` | force [Liquid Glass](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22Liquid%20Glass%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[liquid-glass|Liquid Glass]]--> for this process; wins over `uikit.conf` ([liquid-glass.md](liquid-glass.md)) |
| `UIKIT_JELLY=on\|off\|1\|0` | force the elastic [jelly](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22jelly%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[jelly|jelly]]--> deformation on or off for this process; wins over `uikit.conf` ([jelly.md](jelly.md)) |
| `UIKIT_JELLY_INTENSITY=<0..1.5>` | jelly strength for this process; wins over `uikit.conf` |
| `UIKIT_REDUCE_MOTION=1\|0` | pretend the desktop asks (or does not ask) for reduced motion; jelly and bounces switch off |
| `UIKIT_ICON_THEME=<name>` | icon theme used by `themedIcon()` and friends ([icons.md](icons.md)) |
| `UIKIT_LANGUAGE=<code>` | UI language, e.g. `es`, `de_DE`; first source consulted ([translating.md](translating.md)) |
| `UIKIT_LOCALEDIR=<dir>` | extra directory with `<lang>/LC_MESSAGES/<domain>.mo`, searched first |

## Rendering and platform

| Variable | Effect |
|---|---|
| `UIKIT_RENDERER=vulkan\|opengl` | choose the backend (default: [Vulkan](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22Vulkan%22%20is%20on%20the%20Linux%20desktop%20and%20in%20graphical%20applications%2C%20with%20an%20everyday%20analogy%20and%20no%20jargon. "Explain it with Google's AI (AI Mode)")<!--[[vulkan|Vulkan]]--> if available, else [OpenGL](https://www.google.com/search?udm=50&q=I%27m%20not%20an%20expert%3A%20what%20is%20%22OpenGL%22%20in%20the%20world%20of%20desktop%20applications%20and%20graphics%3F%20Tell%20me%20with%20a%20simple%20analogy. "Explain it with Google's AI (AI Mode)")<!--[[opengl|OpenGL]]-->) |
| `UIKIT_GLX=1` | do not restrict EGL to Mesa (opt-out of the hybrid-graphics optimisation below; renderer debugging) |
| `UIKIT_EGL_ALL_VENDORS=1` | on [Wayland](https://www.google.com/search?udm=50&q=I%27m%20not%20an%20expert%3A%20what%20is%20%22Wayland%22%20in%20the%20world%20of%20desktop%20applications%20and%20graphics%3F%20Tell%20me%20with%20a%20simple%20analogy. "Explain it with Google's AI (AI Mode)")<!--[[wayland|Wayland]]--> laptops where Mesa drives every screen uikit loads only Mesa's EGL (saves memory, does not wake the NVIDIA GPU); this loads all vendors again |
| `UIKIT_VK_VALIDATION=1` | enable Vulkan validation layers |
| `UIKIT_HWDEC=auto\|none\|vaapi\|cuda\|vulkan\|vdpau` | hardware video decoding ([media.md](media.md)) |
| `SDL_VIDEO_DRIVER=wayland\|x11` | SDL's own switch; force the backend |
| `WAYLAND_DISPLAY`, `XDG_RUNTIME_DIR` | which compositor to connect to (use a private one for tests) |

## Debugging and tests

| Variable | Effect |
|---|---|
| `UIKIT_VERBOSE=2` | print frames per second and CPU time per frame |
| `UIKIT_SCREENSHOT=<file.png>` | save the first window and quit; refine with `UIKIT_SCREENSHOT_FRAMES=<n>` (frames to render first), `UIKIT_SCREENSHOT_DELAY=<s>` and `UIKIT_SCREENSHOT_WINDOW=last` |
| `UIKIT_I18N_DUMP=<file>` | append every string looked up in the [catalogues](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22translation%20catalogue%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[catalogue|catalogues]]--> ([translating.md](translating.md)) |
| `UIKIT_TEST_SCENE=<name>` | renderer / typography test scenes of the demo app |

Apps may add their own (the stock ones use `UIKIT_DEMO` for scripted screenshot states); they are not part of the library.

For a screenshot without touching your desktop, run the app inside a private [headless](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20using%20Linux%20%28Arch%20or%20Debian%29.%20Explain%20what%20%22headless%22%20is%2C%20what%20it%20is%20for%20when%20programming%20and%20how%20it%20is%20used%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[headless|headless]]--> compositor, see
[getting started](getting-started.md#4-try-it-without-touching-your-desktop-headless).
