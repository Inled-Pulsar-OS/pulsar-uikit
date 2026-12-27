# Jelly: elastic controls

> Reference page. New to programming? Start with the [beginner path](en/README.md) (English) or the [ruta para principiantes](es/README.md) (español); every technical word links to the [glossary](en/glossary.md).

Jelly is the gelatin-like response of the stock controls. A button squashes under the pointer and wobbles back when
released, a switch knob swells and stretches while you drag it, a slider thumb swells as a pill and, like the switch knob, turns from opaque white into glass while held, the window's
traffic lights stretch towards the pointer and [spring](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22spring%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[spring|spring]]--> back, popovers and the segmented control overshoot a little.

The effect was **designed by Angelo Mario Pavia** ([@Agnell02010](https://github.com/Agnell02010)) for the Pulsar OS
GTK theme (`pulsaros-gtk-jelly`, a patched GTK 4 with anisotropic spring physics) and ported to uikit from his
version of the toolkit. The spring constants in the stock [widgets](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22widget%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[widget|widgets]]--> are his.

## Held: white pill to glass

Slider thumbs and switch knobs are opaque white pills at rest. While held or dragged they grow (and stretch, with jelly
on) and turn into a lens of glass of the same pill shape, which refracts the track and whatever is behind them; on
release they cross-fade back to white (0.16 s, both ways). With reduce-motion the swap is instant but the glass still
shows while held; with reduce-transparency the lens is a solid pill.

<picture><source media="(prefers-color-scheme: dark)" srcset="images/components/slider-held-dark.png"><img alt="slider held: glass thumbs" src="images/components/slider-held.png"></picture>
<picture><source media="(prefers-color-scheme: dark)" srcset="images/components/toggle-held-dark.png"><img alt="switch held: glass knobs" src="images/components/toggle-held.png"></picture>

## It costs nothing at rest

Jelly never runs a timer. A widget asks for a frame (`requestAnimationFrame()`) only while one of its springs is
still moving and stops asking the moment it settles (the drag release is the loosest and rings for about 1.5 s;
a click is over in a third of a second). An idle window renders nothing, with [jelly](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22jelly%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[jelly|jelly]]--> on or off. Frames are asked one
display refresh apart, so a 60 Hz panel gets one sample per presented frame.

## Switching it on and off

Three things decide, in this order:

1. **Reduce motion wins.** When the desktop asks for less motion (GNOME *Settings > Accessibility > Reduce
   animation*, i.e. `org.gnome.desktop.interface enable-animations=false`, or `UIKIT_REDUCE_MOTION=1`) nothing
   deforms and nothing bounces: `reducedMotion()` is true and `jellyActive()` is false. Not even `.jelly(true)`
   overrides it. The change is picked up live by running apps.
2. **A per-widget override**, inherited by the widgets inside it:

   ```cpp
   Button("Save").jelly(false);                  // this one stays flat
   Button("Wobble").jelly().jellyIntensity(1.5f);
   HStack({...}).jelly(false);                   // everything inside stays flat
   ```

   `jelly(true)` turns it on for that widget even when the global switch is off; `jellyIntensity(x)` overrides the
   global strength (0 = flat, 1 = as designed, up to 1.5). The same exist on the node as `Widget::setJelly()` and
   `setJellyIntensity()`; `Widget::jellyAmount()` returns the resolved value.
3. **The global setting**, from the environment or `~/.config/pulsar/uikit.conf`:

   ```ini
   [uikit]
   jelly=on            # on | off
   jelly-intensity=1.0 # 0 .. 1.5
   ```

   | Variable | Effect |
   |---|---|
   | `UIKIT_JELLY=on\|off\|1\|0` | for this process; wins over the file |
   | `UIKIT_JELLY_INTENSITY=<0..1.5>` | for this process; wins over the file |
   | `UIKIT_REDUCE_MOTION=1\|0` | pretend the desktop asks (or does not ask) for less motion |

   From code: `jellyMode()`, `setJellyMode(JellyMode::Off)`, `jellyIntensity()`, `setJellyIntensity(0.6f)`,
   `jellyActive()`, `reducedMotion()` (header `<uikit/jelly.hpp>`). The setters write `uikit.conf`, so every running
   uikit app follows without restarting.

Flat controls still show their normal hover, press and focus feedback; only the deformation and the overshoot go.

## Writing a jelly widget of your own

`detail::JellyDeform` (`<uikit/jelly_spring.hpp>`) is the spring the stock widgets use. Keep one per widget:

```cpp
// on press: aim at a squash, at the resolved intensity
m_jelly.setAmount(jellyAmount());
m_jelly.pull(0.93f, 0.93f, 1100.0f, 20.0f);          // scale x, scale y, stiffness, damping
// in draw(): advance it, ask for frames only while it moves, draw through the transform
m_jelly.step(dt);                                     // dt from now() - the last draw
if (!m_jelly.settled()) requestAnimationFrame();      // nothing is scheduled at rest
const Affine2D xf = m_jelly.affine(frame());
painter.fillRoundedRectAffine(frame(), radius, fill, Color::transparent(), 0, xf);
```

`pullAt` springs back around an anchor, `pullDir` follows a drag (stretch along the pointer). The `*Affine`
painter calls (`fillRoundedRectAffine`, `strokeRoundedRectAffine`, `fillLinearGradientAffine`, `drawImageAffine`) draw a
shape under any 2D affine transform; the shader maps each pixel back through the inverse, so edges stay anti-aliased.
See `examples/jelly.cpp` for a window with flat, default and extra-gelatin controls.

## Credits

Jelly physics and the stock spring parameters: Angelo Mario Pavia, from `pulsaros-gtk-jelly` and his uikit changes.
Port, settings, reduce-motion and tests: Pulsar OS.
