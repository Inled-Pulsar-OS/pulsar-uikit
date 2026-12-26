# Shared services

> Reference page. New to programming? Start with the [beginner path](en/README.md) (English) or the [ruta para principiantes](es/README.md) (español); every technical word links to the [glossary](en/glossary.md).

Besides [widgets](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22widget%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[widget|widgets]]-->, `libuikit` provides what several apps used to duplicate. Each has its own page:

| Header | What | Page |
|---|---|---|
| `<uikit/app_icons.hpp>` | icons of installed apps and themed icons (GIO + gdk-pixbuf) | [icons](icons.md) |
| `<uikit/icon.hpp>` | Ionicons icon enum drawn by `Painter::drawIcon` | [icons](icons.md) |
| `<uikit/i18n.hpp>` | [gettext](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22gettext%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[gettext|gettext]]--> translations, [plurals](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22plural%22%20is%20in%20computing%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[plural|plurals]]-->, contexts | [translating](translating.md) |
| `<uikit/media_player.hpp>`, `<uikit/audio.hpp>`, `<uikit/video.hpp>` | [FFmpeg](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20using%20Linux%20%28Arch%20or%20Debian%29.%20Explain%20what%20%22FFmpeg%22%20is%2C%20what%20it%20is%20for%20when%20programming%20and%20how%20it%20is%20used%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[ffmpeg|FFmpeg]]--> player, audio sink, GPU video texture (link `uikit::media`) | [media](media.md) |
| `<uikit/glass.hpp>` | [Liquid Glass](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22Liquid%20Glass%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[liquid-glass|Liquid Glass]]--> on/off and change notifications | [liquid-glass](liquid-glass.md) |
| `<uikit/font.hpp>` | font families, fallbacks, metrics | [theming](theming.md#type-scale) |
| `<uikit/settings.hpp>` (via `App::settings()`) | persistent preferences | [windows](windows.md#settings) |
| `<uikit/scroll_physics.hpp>` | momentum and rubber-band scrolling for custom scrollers | [drawing](drawing.md) |
| `<uikit/json.hpp>` | small [JSON](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22JSON%22%20is%20in%20computing%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[json|JSON]]--> reader | below |

## JSON (`<uikit/json.hpp>`)

`uikit::json::Value` is a minimal, lenient **reader** (no writer), meant for tool output and small API replies.
Malformed input yields null values, never exceptions; missing keys give a null value too.

```cpp
auto doc = uikit::json::Value::parse(text);
std::string name = doc["name"].str("unknown");          // string with fallback
double size      = doc["size"].number(0);
for (const auto& item : doc["items"].array()) { /* … */ }  // array() / object() are empty for other types
```

## Maintaining the icon table

The Ionicons icon behind each `Icon` enumerator is declared in `MAP` (or composed in `CUSTOM`) in `tools/gen_ionicons.py`;
the source SVGs are vendored (pinned release) in `third_party/ionicons/svg`. To add one, append it to `icon.hpp` and to
`MAP`, run `tools/gen_ionicons.py --fetch` once (needs network; refreshes the vendored SVGs) and commit the regenerated
`src/widgets/ionicons_data.inc`. Without `--fetch` the generator is offline and reproducible; `--check` fails when
the committed file is stale. It needs `shapely` and `svgelements` (`pip install`). The `weight` argument of `drawIcon`
is ignored.
