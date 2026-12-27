#include "uikit/widgets/slider.hpp"

#include <algorithm>
#include <cmath>

#include "uikit/app.hpp"
#include "thumb_glass.hpp"
#include "uikit/painter.hpp"

namespace uikit {

namespace {

constexpr float kTrackPx = 5.0f;       // Pulsar: slim 5pt rail
constexpr float kSlideDuration = 0.22f;

}  // namespace

SliderView::SliderView(float value, float min, float max)
    : m_value(std::clamp(value, std::min(min, max), std::max(min, max))), m_min(min), m_max(max), m_visual(m_value) {}

void SliderView::setValue(float value, bool notify) {
    value = std::clamp(value, std::min(m_min, m_max), std::max(m_min, m_max));
    if (m_step > 0) value = m_min + std::round((value - m_min) / m_step) * m_step;
    if (value == m_value && !m_sliding) return;
    m_sliding = false;  // an external value wins over the click animation
    m_value = value;
    if (m_dragging || m_pressed)
        m_visual.set(value);
    else
        m_visual.animateTo(value, now(), Transition{0.34f, Curve::Spring});
    invalidate();
    if (notify && m_onChange) m_onChange(m_value);
}

void SliderView::setRange(float min, float max) {
    m_min = min;
    m_max = max;
    setValue(m_value);
}

void SliderView::setStep(float step) {
    m_step = step;
    setValue(m_value);
}

Size SliderView::measureContent(Size available) {
    const auto& m = theme().metrics;
    float w = std::isfinite(available.width) ? std::max(available.width, 80.0f) : 160.0f;
    return {w, std::max(m.sliderKnobHeight + 8, 28.0f)};
}

float SliderView::fraction() const {
    float range = m_max - m_min;
    return range != 0 ? (m_visual.value(now()) - m_min) / range : 0.0f;
}

Rect SliderView::trackRect() const {
    const auto& m = theme().metrics;
    Rect c = contentRect();
    return {c.x, c.center().y - m.sliderTrackHeight * 0.5f, c.width, m.sliderTrackHeight};
}

Rect SliderView::knobRect(float f) const {
    const auto& m = theme().metrics;
    Rect c = contentRect();
    float travel = c.width - m.sliderKnobWidth;
    return {c.x + travel * std::clamp(f, 0.0f, 1.0f), c.center().y - m.sliderKnobHeight * 0.5f, m.sliderKnobWidth,
            m.sliderKnobHeight};
}

void SliderView::focusRingShape(Rect& rect, CornerRadii& radii) const {
    rect = knobRect(fraction());
    radii = CornerRadii(rect.height * 0.5f);
}

float SliderView::valueAt(float x) const {
    const auto& m = theme().metrics;
    Rect c = contentRect();
    float travel = std::max(1.0f, c.width - m.sliderKnobWidth);
    float f = (x - c.x - m.sliderKnobWidth * 0.5f) / travel;
    float value = std::clamp(m_min + std::clamp(f, 0.0f, 1.0f) * (m_max - m_min), std::min(m_min, m_max),
                             std::max(m_min, m_max));
    if (m_step > 0) value = m_min + std::round((value - m_min) / m_step) * m_step;
    return value;
}

void SliderView::setFromPosition(float x) {
    const float value = valueAt(x);
    if (value == m_value) return;
    m_value = value;
    m_visual.set(value);
    invalidate();
    if (m_onChange) m_onChange(m_value);
}

void SliderView::trackDrag(float x) {
    // GTK range_jelly_track: low-pass the pointer speed over ~60 ms, cap at 4000 px/s.
    const double tNow = now();
    if (m_lastDragUpdateT > 0.0) {
        const double dtD = tNow - m_lastDragUpdateT;
        if (dtD > 0.0001) {
            const float dt = static_cast<float>(dtD);
            const float speed = std::min(std::abs(x - m_lastDragX) / dt, 4000.0f);
            const float alpha = 1.0f - std::exp(-dt / 0.060f);
            m_dragVelocity += (speed - m_dragVelocity) * std::clamp(alpha, 0.0f, 1.0f);
        }
    }
    m_lastDragUpdateT = tNow;
    m_lastDragX = x;
}

void SliderView::startSlideTo(float x) {
    const float target = valueAt(x);
    m_animFrom = m_value;
    m_animTo = target;
    m_animStart = now();
    m_sliding = true;
    invalidate();
}

void SliderView::draw(Painter& p) {
    const Theme& t = theme();
    const auto& c = t.colors;
    const bool dark = t.isDark();
    const double tNow = now();
    const float dt = m_springT > 0.0 ? static_cast<float>(tNow - m_springT) : 0.0f;
    m_springT = tNow;

    // Trough click animation (GTK range_anim_tick): 0.22 s, ease-out cubic, capsule stays on screen.
    if (m_sliding) {
        const float u = static_cast<float>((tNow - m_animStart) / kSlideDuration);
        float value;
        if (u >= 1.0f) {
            value = m_animTo;
            m_sliding = false;
        } else {
            const float eased = 1.0f - std::pow(1.0f - u, 3.0f);
            value = m_animFrom + (m_animTo - m_animFrom) * eased;
        }
        if (m_step > 0) value = m_min + std::round((value - m_min) / m_step) * m_step;
        value = std::clamp(value, std::min(m_min, m_max), std::max(m_min, m_max));
        if (value != m_value) {
            m_value = value;
            m_visual.set(value);
            if (m_onChange) m_onChange(m_value);
        }
        invalidate();
    }

    const float f = std::clamp(fraction(), 0.0f, 1.0f);
    const Rect track = trackRect();
    const Rect base = knobRect(f);

    // Track: slim rail with the accent fill up to the handle.
    const float trackRadius = track.height * 0.5f;
    p.fillRoundedRect(track, trackRadius, dark ? Color::white(0.18f) : Color::black(0.14f));
    const Rect filled{track.x, track.y, std::max(track.height, base.center().x - track.x), track.height};
    p.fillRoundedRect(filled, trackRadius, c.accent);

    // Jelly springs, updated every frame like the GTK tick callbacks.
    const bool grabbing = m_pressed || m_dragging;
    if (grabbing) {
        // range_jelly_tick: with no drag events for 55 ms, the sampled speed decays fast.
        if (tNow - m_lastDragUpdateT > 0.055) m_dragVelocity *= 0.55f;
    } else {
        m_dragVelocity = 0.0f;
    }
    const float norm = grabbing ? std::clamp(m_dragVelocity / 1800.0f, 0.0f, 1.0f) : 0.0f;
    const float amount = jellyAmount();  // 0 = no jelly: the pill still grows smoothly while held
    const float stretch = grabbing ? 0.32f * norm : 0.0f;
    const float held = grabbing || m_sliding || m_forceHeld ? 1.0f : 0.0f;
    const float targetX = 1.0f + held * (0.14f + (0.10f + stretch) * amount);
    const float targetY = 1.0f + held * (0.14f + (0.04f - stretch * 0.72f) * amount);
    m_sx.step(targetX, dt, 620.0f, 12.0f);
    m_sy.step(targetY, dt, 620.0f, 12.0f);

    // Thumb: a white pill (macOS / iOS). Held or dragged it keeps the same shape and only swells, springing
    // back on release; the jelly stretch squashes it along the drag. Scales are clamped like gtkwidget.c.
    const float sx = std::clamp(m_sx.value, 0.80f, 1.30f);
    const float sy = std::clamp(m_sy.value, 0.86f, 1.24f);
    const Rect thumb{base.center().x - base.width * sx * 0.5f, base.center().y - base.height * sy * 0.5f,
                     base.width * sx, base.height * sy};
    const float r = thumb.height * 0.5f;
    const float lift = std::clamp((sy - 1.0f) / 0.14f, 0.0f, 1.0f);  // a bigger pill floats a little higher
    // White pill -> glass while held (same shape, only the material changes), back to white on release.
    detail::thumbGlassTo(m_glass, grabbing || m_sliding || m_forceHeld, tNow);
    const float glass = std::clamp(sample(m_glass), 0.0f, 1.0f);
    // Exterior shadow: it never shows through the glass.
    p.drawShadow(thumb, r, Color::black((dark ? 0.42f : 0.22f) + 0.06f * lift), 3.5f + 1.5f * lift, {0, 1.5f}, 0,
                 true);
    if (glass < 0.999f) {
        p.pushOpacity(1.0f - glass);
        p.fillRoundedRect(thumb, r, Color::white(), dark ? Color::white(0.16f) : Color::black(0.07f), 0.5f);
        p.pushClip({thumb.x, thumb.y, thumb.width, thumb.height * 0.5f});
        p.strokeRoundedRect(thumb.inset(0.5f), r - 0.5f, Color::white(dark ? 0.22f : 0.92f), 0.7f);
        p.popClip();
        p.popOpacity();
    }
    detail::drawThumbGlass(p, t, thumb, glass);

    // Frames only while something still moves: the handle springs, the capsule growth, the trough slide, a value
    // glide, or the pointer-speed estimate decaying while the pointer rests on a held handle. Nothing at rest.
    if (grabbing && m_dragVelocity < 1.0f) m_dragVelocity = 0.0f;
    const bool speedDecaying = grabbing && m_dragVelocity > 0.0f;
    if (!m_sx.settled(targetX) || !m_sy.settled(targetY) || speedDecaying || m_sliding ||
        m_visual.isAnimating(now())) {
        requestAnimationFrame();
    }
}

bool SliderView::onPointerDown(const PointerEvent& e) {
    if (e.button != MouseButton::Left) return false;
    m_pressed = true;
    m_dragging = false;
    m_sliding = false;
    m_pressX = e.position.x;
    m_dragVelocity = 0;
    m_lastDragT = m_lastDragUpdateT = now();
    m_lastDragX = e.position.x;
    m_springT = now();
    const Rect knob = knobRect(fraction());
    if (knob.outset(2).contains(e.position)) {
        m_dragging = true;
        m_grabOffset = knob.center().x - e.position.x;
    } else {
        m_grabOffset = 0;
        startSlideTo(e.position.x);
    }
    invalidate();
    return true;
}

void SliderView::onPointerMove(const PointerEvent& e) {
    if (!m_pressed) return;
    if (!m_dragging) {
        if (std::abs(e.position.x - m_pressX) <= 4.0f) return;
        // A drag started on the trough stops the slide and grabs the handle under the pointer.
        m_dragging = true;
        m_sliding = false;
        m_grabOffset = 0;
        m_lastDragT = now();
        m_lastDragUpdateT = now();
        m_lastDragX = e.position.x;
        m_dragVelocity = 0;
    }
    trackDrag(e.position.x + m_grabOffset);
    setFromPosition(e.position.x + m_grabOffset);
}

void SliderView::onPointerUp(const PointerEvent& /*e*/) {
    m_pressed = false;
    m_dragging = false;
    m_dragVelocity = 0;
    m_springT = now();
    invalidate();
}

bool SliderView::onKeyDown(const KeyEvent& e) {
    float step = m_step > 0 ? m_step : (m_max - m_min) / 20.0f;
    if (e.key == Key::Left || e.key == Key::Down) {
        setValue(m_value - step, true);
        return true;
    }
    if (e.key == Key::Right || e.key == Key::Up) {
        setValue(m_value + step, true);
        return true;
    }
    return false;
}

}  // namespace uikit
