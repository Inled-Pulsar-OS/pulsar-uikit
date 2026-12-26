# Liquid Glass

**What you will understand:** what a "material" is, how the glass effect is achieved and how you use it with a single line.

## A material, not a colour

If you look through the frosted glass of a shower screen you see blurry shapes of what is behind it. A [material](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22material%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[material|material]]--> is a "kind of glass" that the library knows how to draw. You do not draw the glass: you ask for a material and the theme decides how it is painted (depending on light/dark and the user's setting). The whole set of effects is called [Liquid Glass](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22Liquid%20Glass%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[liquid-glass|Liquid Glass]]-->.

What it does inside, in everyday words:

1. **Blur** ([blur](https://www.google.com/search?udm=50&q=I%27m%20not%20an%20expert%3A%20what%20is%20%22blur%22%20in%20the%20world%20of%20desktop%20applications%20and%20graphics%3F%20Tell%20me%20with%20a%20simple%20analogy. "Explain it with Google's AI (AI Mode)")<!--[[blur|blur]]-->): it takes what is behind the glass and softens it (the frosting).
2. **Tint**: it lays a veil of colour on top so text stays readable.
3. **Lens** ([refraction](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20refraction%20of%20light%20is%20and%20how%20a%20liquid%20glass%20effect%20imitates%20it%20in%20a%20user%20interface%2C%20with%20an%20everyday%20analogy. "Explain it with Google's AI (AI Mode)")<!--[[refraction|refraction]]-->): at the **edge** of the glass the background bends, like at the edge of a water drop or a magnifying glass. That gives the feeling of thickness.
4. **Rim light**: a thin line of light, stronger where the edge faces the light.

All of it happens on the graphics card ([GPU](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22GPU%22%20is%20on%20the%20Linux%20desktop%20and%20in%20graphical%20applications%2C%20with%20an%20everyday%20analogy%20and%20no%20jargon. "Explain it with Google's AI (AI Mode)")<!--[[gpu|GPU]]-->) and only where there is glass.

## The materials

| Material | What for |
|---|---|
| `Sidebar` | side bar |
| `Titlebar` | title/tool bar |
| `Popover` | small pop-ups and alerts |
| `Menu` | [menus](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22menu%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[menu|menus]]--> |
| `Glass` | regular glass: cards, groups of buttons |
| `GlassClear` | almost no blur, for photos and video |
| `Knob` | the little bead of switches and sliders |

Stock widgets already use them ([sidebar](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22Sidebar%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[sidebar|sidebar]]-->, menus, switches...). You only ask for them for your own pieces:

```cpp
auto card = VStack({...}).padding(20).background(Material::Glass).cornerRadius(22);   // fragment
auto fab  = Button("Play").style(ButtonStyle::Glass);                                  // glass button
```

## The code

<!-- example: docs/tutorials/code/c08-glass.cpp -->
```cpp
#include <uikit/uikit.hpp>
using namespace uikit;

int main() {
    App app("concept-glass", "es.example.ConceptGlass");
    auto& window = app.createWindow({.title = "Liquid Glass", .width = 520, .height = 340});

    // The BACKGROUND: a drawing with colours and stripes. Glass needs something to "bend" behind it.
    auto backdrop = Canvas([](Painter& p, const Rect& r) {
        const auto& c = theme().colors;
        p.fillLinearGradient(r, 0, c.blue, c.pink, {r.x, r.y}, {r.x + r.width, r.y + r.height});
        for (float x = r.x; x < r.x + r.width; x += 28) p.fillRect({x, r.y, 10, r.height}, Color::hex(0xFFFFFF).withAlpha(0.35f));
    });

    // The CARD: a VStack with a Glass material as its background. We only say "glass"; the library does the rest.
    auto card = VStack({Label("Now playing").font(TextStyle::Headline),
                        Label("Track name").secondary(),
                        Button("Play").style(ButtonStyle::Glass)})  // a glass button
                    .spacing(8)
                    .padding(20)
                    .background(Material::Glass)
                    .cornerRadius(22);

    // ZStack = layers on top of each other: the background first, the card above, centred.
    window.setContent(ZStack({backdrop, card}).align(Alignment::Center));
    return app.run();
}
```

![A glass card with a button over a blue-to-pink gradient background with stripes](../../images/tutorials/c08-glass.png)

Look at the card's edge: the stripes curve as they approach the edge and the inside is blurred. Two rules of use:

* **Glass needs content behind it** (a picture, scrolling rows, a video). Over a flat background there is nothing to bend and it looks like any rectangle. That is why the example draws stripes.
* **Do not stack glass on glass.** Use `Glass` for the container and flat colours inside.

## Switching it off

The user can switch Liquid Glass off (Settings > Appearance). Materials are then drawn in the classic style: a translucent blur without a lens. You do nothing. To test: `UIKIT_LIQUID_GLASS=off` and `on`; and `UIKIT_NO_TRANSPARENCY=1` makes everything solid (for people who prefer less transparency).

If you want *your whole window* to be translucent, showing the desktop behind it, that is a different thing: `WindowOptions{.backgroundBlur = true, .backgroundOpacity = 0.6}` (done by the desktop's [compositor](https://www.google.com/search?udm=50&q=I%27m%20not%20an%20expert%3A%20what%20is%20%22compositor%22%20in%20the%20world%20of%20desktop%20applications%20and%20graphics%3F%20Tell%20me%20with%20a%20simple%20analogy. "Explain it with Google's AI (AI Mode)")<!--[[compositor|compositor]]-->, where supported).

## Reference

[Liquid Glass](../../liquid-glass.md): every `MaterialStyle` field, the lens model and performance.

## Try changing

* `Material::Glass` to `Material::GlassClear` and `cornerRadius(22)` to `cornerRadius(40)`: almost transparent, rounder glass. (Tested.)
* Start with `UIKIT_LIQUID_GLASS=off ./tutorial-c08-glass` and compare the edges: they lose the lens. (Tested in an isolated session.)

---
[Previous: jelly](07-jelly.md) · [Index](../README.md) · Next: [Translations](09-translations.md)
