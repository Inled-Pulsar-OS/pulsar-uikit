#pragma once

#include <functional>

#include "../control.hpp"
#include "../jelly_spring.hpp"

namespace uikit {

/// Horizontal slider. The thumb is a white pill; while it is held or dragged it grows and turns into a lens of glass
/// of the same shape (`Material::Knob`), cross-fading back to white on release (about 0.16 s; instant with reduce-motion).
class SliderView : public ControlView {
public:
    SliderView(float value, float min, float max);

    void setValue(float value, bool notify = false);
    [[nodiscard]] float value() const { return m_value; }
    void setRange(float min, float max);
    void setStep(float step);
    void setOnChange(std::function<void(float)> fn) { m_onChange = std::move(fn); }

    Size measureContent(Size available) override;
    [[nodiscard]] bool expandsContent(Axis axis) const override { return axis == Axis::Horizontal; }
    void draw(Painter& painter) override;
    bool onPointerDown(const PointerEvent& e) override;
    void onPointerMove(const PointerEvent& e) override;
    void onPointerUp(const PointerEvent& e) override;
    bool onKeyDown(const KeyEvent& e) override;

    /// Test and screenshot hook: keeps the thumb in its held (glass) state without a pointer.
    void holdForTesting(bool held) {
        m_forceHeld = held;
        invalidate();
    }
    /// Thumb glass amount now: 0 = opaque white pill, 1 = glass.
    [[nodiscard]] float thumbGlass() const { return m_glass.value(now()); }

protected:
    void focusRingShape(Rect& rect, CornerRadii& radii) const override;

private:
    [[nodiscard]] Rect trackRect() const;
    [[nodiscard]] Rect knobRect(float fraction) const;
    [[nodiscard]] float fraction() const;
    [[nodiscard]] float valueAt(float x) const;
    void setFromPosition(float x);
    void trackDrag(float x);
    void startSlideTo(float x);

    float m_value;
    float m_min;
    float m_max;
    float m_step = 0;
    float m_grabOffset = 0;
    float m_pressX = 0;
    bool m_pressed = false;
    bool m_dragging = false;
    float m_lastDragX = 0;
    double m_lastDragT = 0;
    double m_lastDragUpdateT = 0;
    float m_dragVelocity = 0;  // low-pass pointer speed, px/s
    detail::JellySpring m_sx{1.0f};  // GTK range jelly knob scale (raw, no render clamp)
    detail::JellySpring m_sy{1.0f};
    double m_springT = 0;
    // Trough click: 0.22s ease-out slide with the pill held up, like range_anim_*.
    bool m_sliding = false;
    float m_animFrom = 0;
    float m_animTo = 0;
    double m_animStart = 0;
    bool m_forceHeld = false;
    Animated<float> m_glass{0.0f};  // white pill -> glass cross-fade while held
    Animated<float> m_visual;  // springs after programmatic value changes
    std::function<void(float)> m_onChange;
};

class Slider : public WidgetHandle<Slider, SliderView> {
public:
    explicit Slider(float value = 0.5f, float min = 0.0f, float max = 1.0f)
        : WidgetHandle(std::make_shared<SliderView>(value, min, max)) {}
    Slider& range(float min, float max) { return apply([&](SliderView& n) { n.setRange(min, max); }); }
    Slider& step(float s) { return apply([&](SliderView& n) { n.setStep(s); }); }
    Slider& onChange(std::function<void(float)> fn) {
        return apply([&](SliderView& n) { n.setOnChange(std::move(fn)); });
    }
    void setValue(float v) { m_node->setValue(v); }
    [[nodiscard]] float value() const { return m_node->value(); }
};

}  // namespace uikit
