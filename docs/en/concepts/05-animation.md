# Animation

**What you will understand:** how uikit makes things move smoothly instead of jumping.

## A value that travels

When something "jumps" from one place to another it feels abrupt. An [animation](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22animation%22%20is%20in%20computing%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[animation|animation]]--> splits the jump into many small steps over some time: like the drawings of a flipbook (a little booklet you flick through quickly).

In uikit this is done by an `Animated<float>` ([Animated](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22Animated%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[animated|Animated]]-->): a number that, instead of changing at once, **travels** from where it is to where you say. Only three operations matter:

| What you do | In code | Meaning |
|---|---|---|
| Give the order | `value.animateTo(target, now(), transition)` | "go there with this transition" (nothing moves yet) |
| Ask where it is | `sample(value)` | "what is your value **right now**?" |
| Jump without animating | `value.set(x)` | "place yourself there now" |

This is called [sampling](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20it%20means%20to%20sample%20an%20animation%20%28compute%20its%20value%20on%20every%20frame%20from%20the%20elapsed%20time%29%20in%20graphics%20programming%2C%20with%20an%20analogy%20and%20a%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[sampling|sampling]]-->: every time a [frame](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22frame%22%20mean%3F%20Explain%20it%20in%20plain%20words%2C%20with%20an%20analogy%20and%20a%20short%20example. "Explain it with Google's AI (AI Mode)")<!--[[frame|frame]]--> is drawn (a "photo" of the window; about 60 a second) the value of that moment is asked for. That is why animations are smooth and need no timers of yours.

## Transition and curve

A [Transition](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22transition%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[transition|Transition]]--> says how long it lasts (`duration`, in seconds) and which **curve** it follows ([easing curve](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22easing%20curve%22%20mean%3F%20Explain%20it%20in%20plain%20words%2C%20with%20an%20analogy%20and%20a%20short%20example. "Explain it with Google's AI (AI Mode)")<!--[[easing-curve|easing curve]]-->). It is the difference between a car that always drives at 50 km/h and one that starts slowly and brakes gently:

* `Linear`: constant speed, a bit robotic.
* `EaseOut`: starts fast and **slows down** on arrival. The usual choice.
* `Spring` ([spring](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22spring%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[spring|spring]]-->): arrives, overshoots a little and settles, like a spring.
* `Bouncy`: the same with more bounce (for pop-ups).

Shortcuts: `Transition::fast()` (0.15 s), `standard()` (0.25 s), `spring()`, `bouncy()`.

## Asking for more frames

uikit does not draw continuously (it would drain the battery): it draws only when something changes. A running animation says "I need another frame" with `requestAnimationFrame()`. `sample()` already does that for you while the value moves; when it arrives it stops asking and the window goes back to using nothing.

## The code

Three dots make the same trip with three different curves.

<!-- example: docs/tutorials/code/c05-animation.cpp -->
```cpp
#include <uikit/uikit.hpp>
using namespace uikit;

// A custom widget with three dots travelling left to right, each with a different curve.
class RaceView : public Widget {
public:
    Size measureContent(Size) override { return {400, 120}; }

    // Called from the button. animateTo moves nothing yet: it only says "go there with this transition".
    void go() {
        m_right = !m_right;
        float target = m_right ? 1.0f : 0.0f;
        m_linear.animateTo(target, now(), Transition{1.0f, Curve::Linear});
        m_ease.animateTo(target, now(), Transition{1.0f, Curve::EaseOut});
        m_spring.animateTo(target, now(), Transition::bouncy(1.0f));
        requestAnimationFrame();  // "I need another frame"
    }

    void draw(Painter& p) override {
        Rect r = contentRect();
        const Animated<float>* rows[] = {&m_linear, &m_ease, &m_spring};
        for (int i = 0; i < 3; ++i) {
            float y = r.y + 20 + 40.0f * i;
            p.fillRoundedRect({r.x, y - 2, r.width, 4}, 2, theme().colors.fill);
            // sample() = "where is the dot RIGHT NOW?" and asks for more frames while it moves.
            float t = sample(*rows[i]);
            p.fillCircle({r.x + 10 + t * (r.width - 20), y}, 10, theme().colors.accent);
        }
    }

private:
    bool m_right = false;
    Animated<float> m_linear{0.0f}, m_ease{0.0f}, m_spring{0.0f};
};

int main() {
    App app("concept-animation", "es.example.ConceptAnimation");
    auto& window = app.createWindow({.title = "Animation", .width = 460, .height = 280});
    auto race = Custom<RaceView>();
    window.setContent(VStack({Label("Linear / ease-out / bouncy"), race,
                              Button("Go!").style(ButtonStyle::Prominent).onClick([race] { race.node()->go(); })})
                          .spacing(12)
                          .padding(24));
    return app.run();
}
```

![Three tracks with a blue dot at the left of each and a Go! button](../../images/tutorials/c05-animation.png)

Press **Go!**: the top dot (linear) goes at constant speed, the middle one slows at the end, and the bottom one overshoots a little and comes back (bounce). Press again and they return.

This example creates a custom widget (`RaceView`). If classes are not comfortable yet, no problem: look only at `go()` (the order) and `draw()` (the question with `sample`). More about custom widgets in [Custom drawing](../../drawing.md).

uikit's controls (buttons, switches) **already animate by themselves**: hover, press, focus. You only animate when you make a custom widget. And before adding decorative motion, check `reducedMotion()` (see [Jelly](07-jelly.md)): some people find movement uncomfortable.

## Reference

[Animation](../../animation.md).

## Try changing

* Put `Transition{3.0f, Curve::Linear}` on the first line of `go()`: the linear dot takes 3 s, and you can see the speed differences among the three.
* Change `Transition::bouncy(1.0f)` to `Transition::spring(1.0f)`: less bounce.

(Both tested: they compile and start.)

---
[Previous: the UI thread](04-ui-thread.md) · [Index](../README.md) · Next: [Themes](06-themes.md)
