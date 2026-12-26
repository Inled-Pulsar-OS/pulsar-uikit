# Layout: where everything goes

**What you will understand:** how uikit decides the size and position of every widget without you calculating a single pixel.

## Layout = placing

[Layout](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22layout%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[layout|Layout]]--> is how the space inside the window is shared out. It is like arranging books on a shelf: you decide which book goes where and how much room it takes. In uikit you almost never say "put this at position 120, 40". You say **which container** holds which things and the container shares out the room.

## Three containers

They are called [VStack](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22VStack%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[vstack|VStack]]-->, [HStack](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22HStack%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[hstack|HStack]]--> and [ZStack](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22ZStack%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[zstack|ZStack]]-->:

| Container | Places its children... | Picture |
|---|---|---|
| **VStack** | one **below** the other | a pile of plates |
| **HStack** | one **beside** the other | books in a row |
| **ZStack** | one **on top of** the other | stacked transparencies |

You can mix them: a VStack with an HStack inside, and inside that another VStack... that is how every screen is built.

```
VStack                   HStack                    ZStack
┌───────┐                ┌───┬───┬───┐             ┌───────────┐
│  A    │                │ A │ B │ C │             │ backdrop  │
├───────┤                └───┴───┴───┘             │  ┌─────┐  │
│  B    │                                          │  │card │  │
├───────┤                                          │  └─────┘  │
│  C    │                                          └───────────┘
└───────┘
```

## The settings you will use most

* `.spacing(12)`: gap between children.
* `.padding(24)`: the [padding](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22padding%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[padding|padding]]--> is the margin **inside** a widget, like the white border of a photo.
* `Spacer()`: a [Spacer](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22Spacer%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[spacer|Spacer]]--> is an invisible spring that takes all the free room and pushes the others apart.
* `.flex(n)`: [flex](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22flex%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[flex|flex]]--> shares the free room among siblings in proportion (1 : 2 : 3...).
* `.width(120)`, `.height(40)`: fixed size. `.fillWidth()`: "grow as much as you can".
* `.align(Alignment::Center)`: where the group sits and how the children line up.

All of them are [modifiers](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22modifier%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[modifier|modifiers]]-->: functions that return the same widget, so they chain together ([fluent](https://www.google.com/search?udm=50&q=I%20want%20to%20learn%20C%2B%2B%20from%20scratch%3A%20what%20is%20%22fluent%20API%22%2C%20what%20is%20it%20for%3F%20Show%20me%20a%20minimal%20example%20explained%20line%20by%20line. "Explain it with Google's AI (AI Mode)")<!--[[fluent-api|fluent]]--> style): `Label("x").padding(8).background(...).cornerRadius(8)`.

## The code

<!-- example: docs/tutorials/code/c02-layout.cpp -->
```cpp
#include <uikit/uikit.hpp>
using namespace uikit;

// A little coloured box with text: it lets us "see" the size each thing takes.
static Label box(const char* text, Color color) {
    return Label(text).verbatim().foreground(theme().colors.onAccent).background(color).cornerRadius(8).padding(8, 14);
}

int main() {
    App app("concept-layout", "es.example.ConceptLayout");
    auto& window = app.createWindow({.title = "Layout", .width = 480, .height = 400});
    const auto& c = theme().colors;

    window.setContent(
        VStack({Label("1. A Spacer pushes things apart").secondary(),
                HStack({box("A", c.blue), Spacer(), box("B", c.orange)}),  // the Spacer eats the free space

                Label("2. flex shares the free space 1 : 2").secondary(),
                HStack({box("flex 1", c.green).fillWidth().flex(1), box("flex 2", c.purple).fillWidth().flex(2)}).spacing(8),

                Label("3. Fixed size and padding").secondary(),
                HStack({box("width 120", c.red).width(120), box("padding 20", c.teal).padding(20)}).spacing(8),

                Label("4. A VStack aligned to the centre").secondary(),
                VStack({box("short", c.pink), box("a longer box", c.indigo)}).align(Alignment::Center).fillWidth()})
            .spacing(10)
            .padding(24));
    return app.run();
}
```

![Four rows of coloured boxes illustrating Spacer, flex, fixed size and alignment](../../images/tutorials/c02-layout.png)

Look at row 1: `A`, a `Spacer()` and `B`. The Spacer eats all the free room, so A stays on the left and B on the right. In row 2 the free room is shared 1:2 between the green and purple boxes.

## How uikit thinks: two rounds

Inside, layout is two questions:

1. **Measure** (from children up to the parent): the parent asks "how much room do you want?" and each child answers with its ideal size.
2. **Arrange** (from the parent down to the children): the parent shares the real room and tells each child "your rectangle is this one".

Like moving house: first you measure each piece of furniture, then you decide where it goes.

## Points, not pixels

All measurements are in [points](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22point%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[point|points]]-->. A point is not a physical pixel: on a normal screen 1 point = 1 pixel, but on a high-density screen ([HiDPI](https://www.google.com/search?udm=50&q=I%27m%20not%20an%20expert%3A%20what%20is%20%22HiDPI%22%20in%20the%20world%20of%20desktop%20applications%20and%20graphics%3F%20Tell%20me%20with%20a%20simple%20analogy. "Explain it with Google's AI (AI Mode)")<!--[[hidpi|HiDPI]]-->, "Retina") 1 point = 2 or more pixels. That way your window is the same physical size on any screen and text stays sharp. You write `width(120)` and the library applies the [scale factor](https://www.google.com/search?udm=50&q=I%27m%20not%20an%20expert%3A%20what%20is%20%22scale%20factor%22%20in%20the%20world%20of%20desktop%20applications%20and%20graphics%3F%20Tell%20me%20with%20a%20simple%20analogy. "Explain it with Google's AI (AI Mode)")<!--[[scale|scale factor]]-->. To try it: `UIKIT_SCALE=2 ./my-app`.

## Reference

[Layout and modifiers](../../layout.md).

## Try changing

* `flex(2)` to `flex(3)`: the purple box gets even wider compared with the green one.
* In row 4, `Alignment::Center` to `Alignment::Trailing`: the boxes stick to the right.

(Both tested: they compile and start.)

---
[Previous: widget tree](01-widget-tree.md) · [Index](../README.md) · Next: [State and events](03-state-and-events.md)
