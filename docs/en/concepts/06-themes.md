# Themes: colours and fonts

**What you will understand:** why your app switches from light to dark by itself, and how to use the system's colours instead of inventing your own.

## The theme is a living "style sheet"

A [theme](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22theme%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[theme|theme]]--> is the set of colours, sizes and fonts that every widget uses. Think of a team's kit: if everyone wears the same one the team looks coherent, and if the club changes kit it changes for everybody at once.

By default your app follows whatever the user chose on their desktop:

* **Appearance** ([appearance](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22appearance%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[appearance|appearance]]-->): light or dark ([dark mode](https://www.google.com/search?udm=50&q=I%27m%20not%20an%20expert%3A%20what%20is%20%22dark%20mode%22%20in%20the%20world%20of%20desktop%20applications%20and%20graphics%3F%20Tell%20me%20with%20a%20simple%20analogy. "Explain it with Google's AI (AI Mode)")<!--[[dark-mode|dark mode]]-->). It changes live, with no restart.
* **Accent colour** ([accent color](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22accent%20color%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[accent-color|accent color]]-->): the colour of main buttons, selections, switches that are on...

With code you can force it: `app.setAppearanceMode(AppearanceMode::Dark)` (or `Light`, or `System`, the default).

## Use the theme's colours

`theme()` gives you the **current** theme. Inside, `theme().colors` has colours named by their **role**, not their shade: `accent`, `label` (text), `windowBackground`, `separator`, and a palette (`red`, `green`, `blue`...).

Why not just write `Color::hex(0x333333)`? Because that dark grey on a dark background is invisible. `theme().colors.label` **changes by itself** to white or black depending on the appearance. Rule: do not hard-code colours for text and backgrounds; ask the theme.

## Fonts: the style scale

Instead of saying "size 17" you say what *role* the text plays: `LargeTitle`, `Title1`, `Headline`, `Body` (the normal one), `Caption` (small)... and the theme decides size and weight (`.font(TextStyle::Title1)`). If you need a variation: `theme().font(TextStyle::Body).withSize(24).withWeight(FontWeight::Bold)`. The built-in font is Inter; you can register others (see the reference).

## The code

<!-- example: docs/tutorials/code/c06-theme.cpp -->
```cpp
#include <uikit/uikit.hpp>
using namespace uikit;

int main() {
    App app("concept-theme", "es.example.ConceptTheme");
    auto& window = app.createWindow({.title = "Themes", .width = 520, .height = 340});

    // theme() returns the CURRENT colours and sizes. They change by themselves with light/dark and the accent.
    const Theme& t = theme();

    std::vector<Element> swatches;
    for (auto [name, color] : {std::pair{"accent", t.colors.accent}, {"red", t.colors.red}, {"green", t.colors.green},
                               {"purple", t.colors.purple}})
        swatches.push_back(Label(name).verbatim().foreground(t.colors.onAccent).background(color).cornerRadius(8).padding(8, 12));

    window.setContent(
        VStack({Label("Large title").font(TextStyle::LargeTitle),  // the type scale
                Label("Headline").font(TextStyle::Headline),
                Label("Body: the default size"),
                Label("Caption, in secondary colour").font(TextStyle::Caption).secondary(),
                HStack(swatches).spacing(6),  // theme colours, not made up
                HStack({Button("Light").onClick([&app] { app.setAppearanceMode(AppearanceMode::Light); }),
                        Button("Dark").onClick([&app] { app.setAppearanceMode(AppearanceMode::Dark); }),
                        Button("Follow the system").onClick([&app] { app.setAppearanceMode(AppearanceMode::System); })})
                    .spacing(8)})
            .spacing(10)
            .padding(24));
    return app.run();
}
```

![The program in dark mode: text style scale, colour swatches and Light, Dark and Follow the system buttons](../../images/tutorials/c06-theme.png)

Press **Light** and **Dark**: the whole window changes, swatches included (the theme updates itself). To see each appearance without touching your desktop, run with `UIKIT_APPEARANCE=light` or `dark` (an [environment variable](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20using%20Linux%20%28Arch%20or%20Debian%29.%20Explain%20what%20%22environment%20variable%22%20is%2C%20what%20it%20is%20for%20when%20programming%20and%20how%20it%20is%20used%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[environment-variable|environment variable]]-->, a setting you hand to the program when it starts).

## Reference

[Theme, colours and fonts](../../theming.md). For glass materials, read [Liquid Glass](08-liquid-glass.md).

## Try changing

Below the `Label("Body...")` add a big, bold text in the theme's red:

```cpp
Label("Custom").font(t.font(TextStyle::Body).withSize(24).withWeight(FontWeight::Bold)).foreground(t.colors.red),
```

(fragment; tested in the program.) And start it with `UIKIT_APPEARANCE=light ./tutorial-c06-theme` to see the light version.

---
[Previous: animation](05-animation.md) · [Index](../README.md) · Next: [Jelly](07-jelly.md)
