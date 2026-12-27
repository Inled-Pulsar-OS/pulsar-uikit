# `slider`

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/slider-dark.png"><img alt="slider in the UIKit Gallery" src="../images/components/slider.png"></picture>

Header: `#include <uikit/widgets/slider.hpp>`

## `SliderView` (the node)

Horizontal slider. The thumb is a white pill; while it is held or dragged it grows and turns into a lens of glass of the same shape (`Material::Knob`), cross-fading back to white on release (about 0.16 s; instant with reduce-motion).

## `Slider` (the builder you use in application code)

```cpp
explicit Slider(float value = 0.5f, float min = 0.0f, float max = 1.0f)
Slider& range(float min, float max)
Slider& step(float s)
Slider& onChange(std::function<void(float)> fn)
void setValue(float v)
[[nodiscard]] float value() const
```


## Example

![slider example](../examples/screenshots/slider.png)

Complete program, built and screenshotted by `docs/examples/check.sh`: [`examples/slider.cpp`](../examples/slider.cpp)

```cpp
#include <uikit/uikit.hpp>
using namespace uikit;

int main() {
    App app("example-slider", "es.example.Slider");
    auto& window = app.createWindow({.title = "Slider", .width = 400, .height = 180});
    auto value = Label("Volume: 40").verbatim();
    window.setContent(VStack({Slider(40, 0, 100).step(1).onChange([value](float v) {
                                  value.node()->setText("Volume: " + std::to_string(static_cast<int>(v)));
                              }),
                              value})
                          .spacing(12)
                          .padding(24));
    return app.run();
}
```
