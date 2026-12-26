# Tutorial 8: Theme, accent colour, jelly and animation

**What you will build:** an app that switches between light and dark, picks its accent colour, plays with the *jelly* effect
(the gelatin) and has an animation of its own. It is the way to make your app feel **alive** while still respecting what
the user chose on their desktop.

| Dark mode | Light mode |
|---|---|
| ![The window in dark mode](../../images/tutorials/08-theme-dark.png) | ![The window in light mode](../../images/tutorials/08-theme-light.png) |

## 1. Goal

A window with four blocks: appearance (light/dark/system), accent colour (8 buttons), jelly (a "gelatinous" button with a switch and an
intensity) and an animation (a circle that reacts to the pointer).

## 2. New concepts

* A [theme](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22theme%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[theme|theme]]--> is the set of colours, fonts and measurements that all the widgets use. If you use the theme's colours
  (`theme().colors.accent`) instead of inventing your own, your app adapts by itself.
* The [appearance](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22appearance%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[appearance|appearance]]--> is light or dark. With `System` the app **follows** whatever the user chose on the desktop, even
  while the app is open. It is saved in the app's [settings](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22settings%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[settings|settings]]-->.
* The [accent colour](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22accent%20color%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[accent-color|accent colour]]--> is the "emphasis" colour (main button, switches, selection). `accentChoices()` gives you
  a palette of 8 named colours.
* [Jelly](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22jelly%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[jelly|Jelly]]-->: the gelatin effect. Buttons squash a little when pressed and bounce back, a slider's knob
  stretches... It was **designed by Angelo Mario Pavia** ([@Agnell02010](https://github.com/Agnell02010)) for the Pulsar OS GTK theme and
  ported to uikit; the "spring" constants of the controls are his.
* [Animation](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22animation%22%20is%20in%20computing%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[animation|Animation]]-->: in uikit you do not change a value at once, you **ask it to travel** to the destination and the value is computed
  on every drawing. `Animated<float>` keeps that travelling value.
* A [transition](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22transition%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[transition|transition]]--> says how it travels: how long it takes and with which "curve" (for example a [spring](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22spring%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[spring|spring]]--> that overshoots a little and comes back).
* [Reduce motion](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22reduce%20motion%22%20is%20on%20the%20Linux%20desktop%20and%20in%20graphical%20applications%2C%20with%20an%20everyday%20analogy%20and%20no%20jargon. "Explain it with Google's AI (AI Mode)")<!--[[reduce-motion|Reduce motion]]-->: a desktop accessibility option for people who get dizzy or distracted by movement. When active, uikit
  switches jelly and bounces off **always**, even if you ask for them.
* A [modifier](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22modifier%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[modifier|modifier]]--> (`.jelly(false)`, `.padding(...)`) is a method that adjusts a widget and returns the same widget, which is why
  they can be chained.

## 3. The complete code

The file is [`docs/tutorials/code/08-theme.cpp`](../../tutorials/code/08-theme.cpp).

<!-- example: docs/tutorials/code/08-theme.cpp -->
```cpp
#include <uikit/uikit.hpp>
using namespace uikit;

// A widget of our own with an animation: a circle that grows and changes colour when the pointer is over it.
class PulseView : public Widget {
public:
    Size measureContent(Size) override { return {110, 80}; }  // the size it asks for
    [[nodiscard]] bool isInteractive() const override { return true; }

    // Called when the pointer enters or leaves. We do not change the value at once: we ask to move towards it, animated.
    void onHoverChanged(bool hovered) override {
        m_radius.animateTo(hovered ? 32.0f : 18.0f, now(), Transition::spring());
        m_color.animateTo(hovered ? theme().colors.green : theme().colors.accent, now(), Transition::standard());
        requestAnimationFrame();
    }

    // sample() gives the value at this instant and asks for more frames while the animation lasts.
    void draw(Painter& p) override { p.fillCircle(contentRect().center(), sample(m_radius), sample(m_color)); }

private:
    Animated<float> m_radius{18.0f};
    Animated<Color> m_color{theme().colors.accent};
};

int main() {
    App app("tutorial-theme", "es.example.TutorialTheme");
    auto& window = app.createWindow({.title = "Theme and jelly", .width = 560, .height = 520});

    // 1) Light, dark or the system's. The control's 0, 1, 2 follow the order of the list.
    auto appearance = SegmentedControl({"Light", "Dark", "System"}, 2).onChange([&app](int i) {
        app.setAppearanceMode(i == 0 ? AppearanceMode::Light : i == 1 ? AppearanceMode::Dark : AppearanceMode::System);
    });

    // 2) One button for each accent colour in the palette. accentChoices() gives name and colour.
    std::vector<Element> accents;
    for (const AccentChoice& choice : accentChoices())
        accents.push_back(Button(choice.name).controlSize(ControlSize::Small).onClick([&app, c = choice.color] {
            app.setAccentColor(c);
        }));

    // 3) Jelly. The test button changes with the switch and the slider (for this button only).
    auto wobble = Button("Squish me").style(ButtonStyle::Prominent).jelly();
    auto jellyOn = Toggle("Jelly on this button", true).onChange([wobble](bool on) {
        wobble.node()->setJelly(on);
    });
    auto intensity = Slider(1.0f, 0.0f, 1.5f).width(180).onChange([wobble](float v) {
        wobble.node()->setJellyIntensity(v);
    });

    // 4) Does the desktop ask for less motion? If so, jelly and bounces switch off by themselves.
    auto motion = Label(reducedMotion() ? "Reduce motion is ON: everything stays still"
                                        : "Reduce motion is off: animations are welcome")
                      .secondary();

    window.setContent(VStack({Label("Appearance").font(TextStyle::Headline), appearance,
                              Label("Accent colour").font(TextStyle::Headline), HStack(accents).spacing(6),
                              Label("Jelly").font(TextStyle::Headline),
                              HStack({wobble, jellyOn}).spacing(16),
                              HStack({Label("Strength"), intensity}).spacing(10),
                              Label("Animation").font(TextStyle::Headline),
                              HStack({Custom<PulseView>(), Label("Move the pointer over the circle")}).spacing(12),
                              motion})
                          .spacing(10)
                          .padding(24));
    return app.run();
}
```

## 4. What it does, step by step

1. **`PulseView`.** A widget of our own (like tutorial 6's `VideoView`) with two animated values: the circle's radius and colour.
   When the pointer enters (`onHoverChanged`) we **ask** to go to a radius of 32 and to green, with a spring transition (radius) and
   a standard one (colour). When it leaves, we go back. `draw()` draws with the value **of that instant** (`sample`).
2. **Appearance.** The segmented control calls `app.setAppearanceMode(...)` with `Light`, `Dark` or `System`. All the widgets
   change colour at once. It is saved, so next time it starts the same way.
3. **Accents.** A loop goes through `accentChoices()` and creates a button per colour. Each callback captures the colour with `c = choice.color` (an
   *init-capture*: the lambda carries **its own copy** of the colour) and calls `app.setAccentColor(c)`.
4. **Jelly.** The "Squish me" button has `.jelly()`, which turns it on even if the global setting is off. The switch calls
   `setJelly(on)` and the slider `setJellyIntensity(v)` (0 = flat, 1 = as designed, up to 1.5 = extra gelatin). These are settings of **that button**;
   we do not touch the desktop's global configuration.
5. **Reduce motion.** `reducedMotion()` tells whether the desktop asks for it, and the label says so. If it does, the button does not deform however much you move the slider.
6. **Draw and wait.** When nothing moves, the window does not draw: it does not use battery. There are frames only while an animation lasts.

## 5. Build and run

```sh
cmake -S . -B build -G Ninja
cmake --build build
./build/my-theme
```

```cmake
cmake_minimum_required(VERSION 3.21)
project(my-theme CXX)

find_package(uikit REQUIRED)
add_executable(my-theme main.cpp)
target_link_libraries(my-theme PRIVATE uikit::uikit)
```

> Careful: `Light`/`Dark` are **saved** for this app. To go back to the normal behaviour press "System".

## 6. What you will see

The two screenshots above (taken with `UIKIT_APPEARANCE=dark` and `light`, the run-time switch uikit offers for tests; see
[environment variables](../../environment.md)). With the mouse: press "Squish me" and it squashes and bounces; move the
slider towards 0 and it stops deforming; pass over the circle and it grows. Screenshots are still images, so the movement you have to
try yourself.

## 7. Try changing...

1. **Big bounce.** In `PulseView`, change `Transition::spring()` to `Transition::bouncy()`.
2. **Another colour.** Change `theme().colors.green` to `theme().colors.red`. There are also `orange`, `teal`, `purple`...
3. **Follow the system.** Add `auto follow = Button("Follow the desktop accent").onClick([&app] { app.setAccentFollowsSystem(true); });`
   and put it in the `VStack` (for example below the accents).
4. **An always-flat button.** Add `Button("Always flat").jelly(false)` next to `wobble`. Compare them.
5. **Try reduce motion.** Run with `UIKIT_REDUCE_MOTION=1 ./build/my-theme`: no deformation and no bounces.

(We compiled the first four variants.)

## 8. If something fails

* **"Jelly does nothing."** Three possible causes: reduce motion is active (`UIKIT_REDUCE_MOTION` or the desktop option),
  the intensity is 0, or the widget is inside a container with `.jelly(false)`.
* **`error: expected class-name before '{' token`, `'Size' does not name a type`, `'Painter' has not been declared`** (a rain of errors in the
  first lines): `using namespace uikit;` is missing; without it the compiler does not know what `Widget`, `Size` or `Painter` are. We reproduced it by removing that line.
* **The circle does not animate:** remember `requestAnimationFrame()` and draw with `sample(...)`, not with the direct value.
* **When the app opens again it is dark and you did not expect it:** it was saved. Pick "System".
* **Colours look odd in one of the appearances:** use `theme().colors...` instead of fixed colours (`Color::hex(...)`).

## 9. What you have learned

* Widgets use the theme; you change appearance and accent with one line.
* `Animated<T>` + `Transition` = smooth movement without timers.
* Jelly can be tuned per widget; reduce motion always wins.
* You draw only when needed, and that saves battery.

You have finished the tutorial path! Next step: the [explained concepts](../README.md) or the
[reference](../../README.md).

← [Tutorial 7](07-several-windows.md) · [Index](../README.md)
