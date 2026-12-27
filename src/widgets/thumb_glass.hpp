#pragma once

// Shared by the switch and the slider: while held, the white pill thumb turns into a lens of glass of the same shape
// (gtk-jelly: opaque white at rest, glass under the finger, white again on release). The cross-fade is a plain opacity
// ramp, so the silhouette never changes.

#include <algorithm>

#include "uikit/animation.hpp"
#include "uikit/jelly.hpp"
#include "uikit/painter.hpp"
#include "uikit/theme.hpp"

namespace uikit::detail {

/// Cross-fade time between the white pill and the glass lens, in seconds (same ease as the switch travel).
inline constexpr float kThumbGlassFade = 0.16f;

/// Starts the fade towards `held`. With reduce-motion the change is instant (the glass still shows while held).
inline void thumbGlassTo(Animated<float>& glass, bool held, double now) {
    glass.animateTo(held ? 1.0f : 0.0f, now,
                    reducedMotion() ? Transition::none() : Transition{kThumbGlassFade, Curve::EaseOut});
}

/// The lens: clear glass over what is behind the thumb. Its own shadow is off (the caller draws one pill shadow).
[[nodiscard]] inline MaterialStyle thumbGlassStyle(const Theme& t) {
    MaterialStyle s = t.material(Material::Knob);
    s.shadowOpacity = 0;
    // A little body and a crisper hairline than the generic knob, so the lens still reads over a plain card.
    if (s.bezelWidth > 0) {  // 0 = reduce-transparency: keep the solid pill colours
        const bool dark = t.isDark();
        s.tint = dark ? Color::white(0.10f) : Color::white(0.22f);
        s.border = dark ? Color::white(0.24f) : Color::black(0.10f);
    }
    return s;
}

/// Draws the lens over `pill` at `glass` (0..1) opacity; nothing when glass is ~0.
inline void drawThumbGlass(Painter& p, const Theme& t, const Rect& pill, float glass) {
    if (glass <= 0.002f) return;
    p.pushOpacity(std::clamp(glass, 0.0f, 1.0f));
    p.drawMaterial(pill, CornerRadii(pill.height * 0.5f), thumbGlassStyle(t));
    p.popOpacity();
}

}  // namespace uikit::detail
