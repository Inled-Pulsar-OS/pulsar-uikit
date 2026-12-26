# Jelly: gelatin controls

**What you will understand:** what the "jelly" effect is, how to switch it off and why it always respects people who prefer less motion.

## What it is

[jelly](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22jelly%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[jelly|jelly]]--> is the elastic, gelatin-like response of the controls: a button squashes a little under the pointer and wobbles back when released; a switch's knob swells and stretches while you drag it; the window's red-yellow-green buttons stretch towards the pointer and spring back. It is a detail of "feel": it makes the interface seem physical.

> Credit: the effect was **designed by Angelo Mario Pavia** ([@Agnell02010](https://github.com/Agnell02010)) for the Pulsar OS GTK theme (`pulsaros-gtk-jelly`, a patched GTK 4 with spring physics) and was ported to uikit from his version of the toolkit. The spring constants in the stock widgets are his.

Underneath there is spring physics (see [Animation](05-animation.md)), but you do not have to write it: **uikit's controls already come with jelly**.

## It costs nothing at rest

Jelly uses no timers. A widget asks for frames only while its spring is moving and stops asking when it settles. An idle window uses nothing, with jelly on or off.

## How it is switched on and off

Three layers, strongest first:

1. **"Reduce motion" always wins.** If the desktop asks for less animation ([reduce motion](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22reduce%20motion%22%20is%20on%20the%20Linux%20desktop%20and%20in%20graphical%20applications%2C%20with%20an%20everyday%20analogy%20and%20no%20jargon. "Explain it with Google's AI (AI Mode)")<!--[[reduce-motion|reduce motion]]-->, an accessibility option for people whom movement makes dizzy or distracts), nothing deforms or bounces. Not even `.jelly(true)` overrides it. To try it: `UIKIT_REDUCE_MOTION=1`.
2. **Per widget** (its children inherit it):
   * `Button("Save").jelly(false)`: this one stays flat.
   * `Button("Wobble").jelly().jellyIntensity(1.5f)`: more gelatinous (0 = flat, 1 = as designed, up to 1.5).
   * `HStack({...}).jelly(false)`: everything inside stays flat.
3. **The user's global setting** (`UIKIT_JELLY=on|off`, or the file `~/.config/pulsar/uikit.conf`). If you say nothing, this one rules.

Normal animations (hover, focus) keep working with jelly off: only the deformation is removed.

## The code

<!-- example: docs/tutorials/code/c07-jelly.cpp -->
```cpp
#include <uikit/uikit.hpp>
using namespace uikit;

int main() {
    App app("concept-jelly", "es.example.ConceptJelly");
    auto& window = app.createWindow({.title = "Jelly", .width = 560, .height = 200});

    // Is jelly active right now? It depends on the global setting and on the desktop's "reduce motion".
    auto state = Label(reducedMotion() ? "Reduce motion is on: controls stay flat"
                                       : jellyActive() ? "Jelly is on" : "Jelly is off")
                     .secondary();

    window.setContent(
        VStack({HStack({Button("Follows the setting"),
                        Button("Always flat").jelly(false),  // this one never deforms
                        Button("Extra gelatin").jelly().jellyIntensity(1.5f),  // this one, the maximum
                        Toggle("Switch", true)})
                    .spacing(12),
                // a container's setting is inherited by its children
                HStack({Slider(0.4f).width(200), Checkbox("Flat group", true)}).spacing(12).jelly(false),
                state})
            .spacing(20)
            .padding(24));
    return app.run();
}
```

![Normal buttons, one always flat and one with extra gelatin, a switch, a slider and the line "Jelly is on"](../../images/tutorials/c07-jelly.png)

Hover and press each button: the first follows the setting, the second never deforms, the third squashes more. The group below (slider and checkbox) is flat because its container has `.jelly(false)`.
The last line says what state jelly is in **right now** (`jellyActive()`), and whether "reduce motion" is on (`reducedMotion()`).

Try starting it with `UIKIT_REDUCE_MOTION=1 ./tutorial-c07-jelly`: the label says *"Reduce motion is on: controls stay flat"* and no control deforms (checked in an isolated session).

## Reference

[Jelly (technical reference)](../../jelly.md), with the constants and how to write a widget with your own jelly.

## Try changing

* `jellyIntensity(1.5f)` to `jellyIntensity(0.5f)`: gentle gelatin. (Tested.)
* Start with `UIKIT_JELLY=off` and compare.

---
[Previous: themes](06-themes.md) · [Index](../README.md) · Next: [Liquid Glass](08-liquid-glass.md)
