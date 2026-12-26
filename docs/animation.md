# Animation

> Reference page. New to programming? Start with the [beginner path](en/README.md) (English) or the [ruta para principiantes](es/README.md) (español); every technical word links to the [glossary](en/glossary.md).

Complete program: [`examples/animation.cpp`](examples/animation.cpp).

uikit animates by **sampling**: a [widget](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22widget%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[widget|widget]]--> stores an `Animated<T>`, tells it where to go, and reads the interpolated
value every time it draws. Time comes from the window's frame clock, so animations are deterministic and testable.

```cpp
Animated<float> m_radius{18.0f};                                   // current value 18, not animating

void onHoverChanged(bool hovered) override {
    m_radius.animateTo(hovered ? 30.0f : 18.0f, now(), Transition::spring());
}
void draw(Painter& p) override {
    float r = sample(m_radius);                                    // value now; requests frames while running
    p.fillCircle(contentRect().center(), r, theme().colors.accent);
}
```

| API | Meaning |
|---|---|
| `Animated<T>(initial)` | `T` can be `float`, `Color`, `Vec2` (`Point`) or `Rect` |
| `animateTo(target, now, Transition)` | start from the *current* value towards `target` (no-op if already heading there) |
| `set(value)` | jump, no animation |
| `value(now)`, `target()`, `isAnimating(now)` | queries |
| `Widget::sample(a)` | `a.value(now())` and `requestAnimationFrame()` while it is running |

`Transition{duration, curve}` with helpers `Transition::none()`, `fast()` (0.15 s), `standard()` (0.25 s),
`spring(duration = 0.35)` (slight overshoot, knobs and toggles) and `bouncy(duration = 0.45)` (popovers).
Curves: `Linear`, `EaseOut`, `EaseInOut`, `Spring`, `Bouncy`; `applyCurve(curve, t)` maps `t ∈ [0,1]`.

Rules of thumb:

* Use `animateTo` from event handlers, `sample` from `draw`. Never loop with timers to animate.
* Stock controls already animate hover, press, focus and toggling (`ControlView` has `m_hover`, `m_press`,
  `m_focus`). Subclass `ControlView` and read `hoverAmount()`, `pressAmount()`, `focusAmount()` (0..1) to blend your
  own colours.
* Animations only render while running; an idle window costs nothing. Call `requestAnimationFrame()` yourself if
  something other than an `Animated` changes over time (a video frame, a clock).
* `ThemeMetrics::animationFast` and `animation` are the system durations; honour them for consistency.
* Scrolling physics (momentum, rubber band) are in `ScrollPhysics`, usable for your own scrolling widgets, see
  [custom widgets](drawing.md).
* The stock controls also deform elastically ("[jelly](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22jelly%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[jelly|jelly]]-->"); it is per widget and global switchable and always
  yields to the desktop's reduce-motion setting, see [jelly](jelly.md). Check `reducedMotion()` before adding
  decorative motion of your own.
