#include "uikit/ui_translation.hpp"
#include "uikit/widgets/toggle.hpp"

#include <algorithm>
#include <cmath>

#include "../render/font.hpp"
#include "thumb_glass.hpp"
#include "uikit/app.hpp"
#include "uikit/painter.hpp"
#include "uikit/widgets/checkbox.hpp"

namespace uikit {

namespace {
constexpr float kLabelGap = 8;
constexpr float kKnobInset = 2.0f;
// macOS (Tahoe) proportions: 42 x 24 track, white 24 x 20 pill thumb with a 2 pt inset. (iOS uses 51 x 31 with
// a 27 round thumb, too large for dense desktop forms.) The ON colour is the theme accent.
constexpr float kKnobWidth = 24.0f;
constexpr float kKnobHeight = 20.0f;
}  // namespace

// --- BooleanControlView ----------------------------------------------------------------------

BooleanControlView::BooleanControlView(std::string label, bool on)
    : m_label(uiText(label)), m_on(on), m_progress(on ? 1.0f : 0.0f) {}

void BooleanControlView::setOn(bool on, bool animated) {
    if (on == m_on) return;
    m_on = on;
    if (animated)
        m_progress.animateTo(on ? 1.0f : 0.0f, now(), transition());
    else
        m_progress.set(on ? 1.0f : 0.0f);
    invalidate();
}

void BooleanControlView::setLabel(std::string label) {
    m_label = uiText(label);
    invalidateLayout();
}

void BooleanControlView::toggle() {
    if (!isEnabled()) return;
    setOn(!m_on);
    if (m_onChange) m_onChange(m_on);
}

bool BooleanControlView::onPointerDown(const PointerEvent& e) { return e.button == MouseButton::Left; }

void BooleanControlView::onPointerUp(const PointerEvent& e) {
    if (frame().contains(e.position)) toggle();
}

bool BooleanControlView::onKeyDown(const KeyEvent& e) {
    if (e.key == Key::Space && !e.repeat) {
        toggle();
        return true;
    }
    return false;
}

// --- ToggleView ------------------------------------------------------------------------------

Size ToggleView::measureContent(Size /*available*/) {
    const auto& m = theme().metrics;
    float w = m.toggleWidth;
    float h = m.toggleHeight;
    if (!m_label.empty()) {
        Font f = theme().font(TextStyle::Body);
        w += kLabelGap + std::ceil(render::measureText(m_label, f));
        h = std::max(h, f.lineHeight);
    }
    return {w, h};
}

Rect ToggleView::trackRect() const {
    const auto& m = theme().metrics;
    Rect c = contentRect();
    float x = m_label.empty() ? c.x : c.right() - m.toggleWidth;
    return {x, c.center().y - m.toggleHeight * 0.5f, m.toggleWidth, m.toggleHeight};
}

void ToggleView::focusRingShape(Rect& rect, CornerRadii& radii) const {
    rect = trackRect();
    radii = CornerRadii(rect.height * 0.5f);
}

bool ToggleView::onPointerDown(const PointerEvent& e) {
    if (e.button != MouseButton::Left) return false;
    m_leftDown = true;
    m_dragging = false;
    m_dragStart = m_on ? 1.0f : 0.0f;
    m_dragProgress = m_dragStart;
    m_pressX = e.position.x;
    m_lastX = e.position.x;
    m_lastAbsOffset = 0.0f;
    m_dragT = now();
    m_springT = now();
    m_dragVelocity = 0;
    // gtkswitch.c: the handle gives under the finger (1.20 x 1.32 -> render clamps to 1.02 across).
    m_jelly.setAmount(jellyAmount());
    m_jelly.pull(1.200f, 1.320f, 700.0f, 8.0f);
    invalidate();
    return true;
}

void ToggleView::onPointerMove(const PointerEvent& e) {
    if (!m_leftDown) return;
    const float dx = e.position.x - m_pressX;
    if (!m_dragging && std::abs(dx) > 4.0f) m_dragging = true;
    if (!m_dragging) return;
    const double tNow = now();
    const float absOffset = std::abs(dx);
    const double dtD = m_dragT > 0.0 ? tNow - m_dragT : 0.0;
    if (dtD > 0.0005 && dtD < 0.2) {
        const float dt = static_cast<float>(dtD);
        float v = std::min(std::abs(absOffset - m_lastAbsOffset) / dt, 4000.0f);
        const float alpha = std::clamp(dt / 0.060f, 0.0f, 1.0f);
        m_dragVelocity += (v - m_dragVelocity) * alpha;
    }
    m_dragT = tNow;
    m_lastX = e.position.x;
    m_lastAbsOffset = absOffset;
    // gtkswitch.c: squash proportional to how fast the handle is dragged.
    const float speedT = std::clamp(m_dragVelocity / 1300.0f, 0.0f, 1.0f);
    const float s = 0.050f + 0.320f * speedT;
    m_jelly.pull(1.18f + s, 1.32f - s * 0.62f, 820.0f, 10.0f);
    Rect track = trackRect();
    const float travel = std::max(1.0f, track.width - kKnobInset * 2 - kKnobWidth);
    m_dragProgress = std::clamp(m_dragStart + dx / travel, 0.0f, 1.0f);
    m_progress.set(m_dragProgress);
    invalidate();
}

void ToggleView::onPointerUp(const PointerEvent& e) {
    if (!m_leftDown) return;
    m_leftDown = false;
    const bool dragged = m_dragging;
    m_dragging = false;
    bool next = m_on;
    if (dragged) {
        next = m_dragProgress >= 0.5f;
    } else if (frame().contains(e.position)) {
        next = !m_on;
    }
    m_dragVelocity = 0;
    // gtkswitch.c: spring back; the spring keeps whatever speed the drag built up.
    m_jelly.pull(1.0f, 1.0f, 620.0f, 11.0f);
    m_springT = now();
    if (next != m_on) {
        m_progress.set(m_dragProgress);
        setOn(next, true);
        if (m_onChange) m_onChange(m_on);
    } else if (dragged) {
        m_progress.animateTo(m_on ? 1.0f : 0.0f, now(), transition());
    }
    invalidate();
}

void ToggleView::holdForTesting(bool held) {
    m_forceHeld = held;
    if (!m_leftDown) {
        // Same press / release spring the pointer would start.
        m_jelly.setAmount(jellyAmount());
        if (held)
            m_jelly.pull(1.200f, 1.320f, 700.0f, 8.0f);
        else
            m_jelly.pull(1.0f, 1.0f, 620.0f, 11.0f);
        m_springT = now();
    }
    invalidate();
}

void ToggleView::draw(Painter& p) {
    const Theme& t = theme();
    const auto& c = t.colors;
    const bool dark = t.isDark();
    const float on = std::clamp(progress(), 0.0f, 1.0f);
    const float hover = hoverAmount();
    const Rect track = trackRect();
    const float radius = track.height * 0.5f;

    // Track: soft neutral off capsule, accent gradient on. A faint inner rim separates it from the card.
    const Color off = c.toggleOff.mix(Color::white(dark ? 0.05f : 0.06f), hover);
    const Color onFill = c.accent.mix(Color::white(0.05f), hover * 0.5f);
    const Color trackFill = off.mix(onFill, on);
    p.fillRoundedRect(track, radius, trackFill);
    if (on > 0.01f) {
        p.pushOpacity(on);
        p.fillVerticalGradient(track, radius, c.accent.lighter(0.10f).mix(Color::white(0.04f), hover * 0.4f),
                               c.accent.lighter(-0.06f).mix(Color::white(0.02f), hover * 0.4f));
        p.pushClip({track.x, track.y, track.width, track.height * 0.55f});
        p.strokeRoundedRect(track.inset(0.5f), radius - 0.5f, Color::white(0.26f), 0.7f);
        p.popClip();
        p.popOpacity();
    } else {
        p.strokeRoundedRect(track.inset(0.25f), radius - 0.25f, Color::black(dark ? 0.20f : 0.07f), 0.5f);
    }

    // Knob: white pill with a soft shadow.
    // Jelly physics from gtkswitch.c, render scale clamped like gtkwidget.c.
    const double tNow = now();
    const float dt = m_springT > 0.0 ? static_cast<float>(tNow - m_springT) : 0.0f;
    m_springT = tNow;
    m_jelly.step(dt);
    if (!m_jelly.settled()) requestAnimationFrame();  // frames only while the spring moves; none at rest

    const float travel = std::max(0.0f, track.width - kKnobInset * 2 - kKnobWidth);
    const float centerX = track.x + kKnobInset + kKnobWidth * 0.5f + travel * on;
    const float centerY = track.center().y;
    const Rect knob{centerX - kKnobWidth * 0.5f, centerY - kKnobHeight * 0.5f, kKnobWidth, kKnobHeight};
    const float knobRadius = kKnobHeight * 0.5f;
    const bool pressed = m_leftDown || m_forceHeld;
    // Pressed: the same white pill, stretched wider and a little taller (never past the track).
    const Affine2D xf = pressed ? m_jelly.affine(knob, 0.80f, 1.22f, 0.86f, 1.10f) : m_jelly.affine(knob);

    // Shadow follows the deformed silhouette (small blur, so its bounds are enough).
    float minX = 1e9f, minY = 1e9f, maxX = -1e9f, maxY = -1e9f;
    for (const Point corner : {Point{knob.left(), knob.top()}, Point{knob.right(), knob.top()},
                               Point{knob.right(), knob.bottom()}, Point{knob.left(), knob.bottom()}}) {
        const Point q = xf.apply(corner);
        minX = std::min(minX, q.x);
        minY = std::min(minY, q.y);
        maxX = std::max(maxX, q.x);
        maxY = std::max(maxY, q.y);
    }
    const Rect bounds{minX, minY, maxX - minX, maxY - minY};
    // Physical elevation: stronger soft shadow when the knob sits on the neutral OFF track.
    const float shadowA = 0.15f + (1.0f - on) * (dark ? 0.14f : 0.09f);
    // White pill -> glass while held (same shape, only the material changes), back to white on release.
    detail::thumbGlassTo(m_glass, pressed, tNow);
    const float glass = std::clamp(sample(m_glass), 0.0f, 1.0f);
    // Exterior shadow: it never shows through the glass.
    p.drawShadow(bounds, std::min(bounds.width, bounds.height) * 0.48f, Color::black(shadowA), 3.0f, {0, 1.5f}, 0,
                 true);

    if (glass < 0.999f) {
        p.pushOpacity(1.0f - glass);
        p.fillRoundedRectAffine(knob, CornerRadii(knobRadius), Color::white(),
                                dark ? Color::white(0.16f) : Color::black(0.06f), 0.5f, xf);
        if (xf.isIdentity()) {
            p.pushClip({knob.x, knob.y, knob.width, knob.height * 0.5f});
            p.strokeRoundedRect(knob.inset(0.5f), knobRadius - 0.5f, Color::white(dark ? 0.20f : 0.90f), 0.6f);
            p.popClip();
        }
        p.popOpacity();
    }
    // The jelly is a stretch along the drag (axis-aligned for a switch), so the lens takes the deformed bounds.
    detail::drawThumbGlass(p, t, bounds, glass);

    if (!m_label.empty()) {
        Rect cr = contentRect();
        Font f = t.font(TextStyle::Body);
        p.drawText(m_label, {cr.x, cr.y, track.x - cr.x - kLabelGap, cr.height}, f,
                   foreground().value_or(c.label));
    }
}

// --- CheckboxView ----------------------------------------------------------------------------

Size CheckboxView::measureContent(Size /*available*/) {
    const auto& m = theme().metrics;
    float w = m.checkboxSize;
    float h = m.checkboxSize;
    if (!m_label.empty()) {
        Font f = theme().font(TextStyle::Body);
        w += 7 + std::ceil(render::measureText(m_label, f));
        h = std::max(h, f.lineHeight);
    }
    return {w, h};
}

Rect CheckboxView::boxRect() const {
    const float s = theme().metrics.checkboxSize;
    Rect c = contentRect();
    return {c.x, std::round(c.center().y - s * 0.5f), s, s};
}

void CheckboxView::focusRingShape(Rect& rect, CornerRadii& radii) const {
    rect = boxRect();
    radii = CornerRadii(4);
}

void CheckboxView::draw(Painter& p) {
    const Theme& t = theme();
    const auto& c = t.colors;
    const bool dark = t.isDark();
    const float on = std::clamp(progress(), 0.0f, 1.0f);
    const float hover = hoverAmount();
    const float press = pressAmount();
    const Rect box = boxRect();
    const float radius = 4;
    // Jelly pop: the spring overshoot on check/uncheck briefly scales the box.
    const float over = on > 1.0f ? on - 1.0f : (on < 0.0f ? -on : 0.0f);
    const float pop = 1.0f + (std::clamp(over * 1.1f, 0.0f, 0.16f) + press * 0.08f) * jellyAmount();
    const Rect drawnBox{box.center().x - box.width * pop * 0.5f, box.center().y - box.height * pop * 0.5f,
                        box.width * pop, box.height * pop};

    Color offFill = dark ? Color::white(0.08f + 0.04f * hover) : Color::white();
    offFill = offFill.mix(c.controlPressed, press * (1 - std::clamp(on, 0.0f, 1.0f)));
    Color onFill = c.accent.mix(c.accent.lighter(0.08f), hover).mix(c.accentPressed, press);
    if (!dark) p.drawShadow(drawnBox, radius, Color::black(0.10f * (1 - std::clamp(on, 0.0f, 1.0f))), 1.5f, {0, 0.5f});
    p.fillRoundedRect(drawnBox, radius, offFill.mix(onFill, std::clamp(on, 0.0f, 1.0f)),
                      Color::black(dark ? 0.0f : 0.22f).mix(onFill, std::clamp(on, 0.0f, 1.0f)), 0.5f);
    if (dark) p.strokeRoundedRect(drawnBox, radius, Color::white(0.16f * (1 - std::clamp(on, 0.0f, 1.0f))), 0.5f);

    if (on > 0.01f) {
        // Draw the check progressively: short stroke, then the long one.
        const float u = drawnBox.width / 20.0f;
        const Point a{drawnBox.x + 5.0f * u, drawnBox.y + 10.5f * u};
        const Point b{drawnBox.x + 8.5f * u, drawnBox.y + 14.0f * u};
        const Point d{drawnBox.x + 15.0f * u, drawnBox.y + 6.0f * u};
        const float p1 = std::clamp(on * 2.0f, 0.0f, 1.0f);
        const float p2 = std::clamp((on - 0.5f) * 2.0f, 0.0f, 1.0f);
        Color stroke = c.onAccent;
        p.drawLine(a, {a.x + (b.x - a.x) * p1, a.y + (b.y - a.y) * p1}, stroke, 1.8f * u);
        if (p2 > 0.0f) p.drawLine(b, {b.x + (d.x - b.x) * p2, b.y + (d.y - b.y) * p2}, stroke, 1.8f * u);
    }
    if (!m_label.empty()) {
        Rect cr = contentRect();
        Font f = t.font(TextStyle::Body);
        p.drawText(m_label, {cr.x + box.width + 7, cr.y, cr.width - box.width - 7, cr.height}, f,
                   foreground().value_or(c.label));
    }
}

}  // namespace uikit
