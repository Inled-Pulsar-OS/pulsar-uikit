# Changelog

## 0.5.3

Visual retouches requested by Angelo (design). Version unified to 0.5.3 in CMake, PKGBUILD, DEBIAN/control, README,
the Python and Rust bindings and the docs (they were 0.5.0 / 0.5.0 / 0.5.2). `SliderView` changed layout, so
dependents that inline it must be rebuilt.

- Slider: the thumb is a white pill (26 x 16, `sliderKnobWidth/Height`), no longer a squircle. Held or dragged it
  keeps the same white pill and only swells (springs back on release); the translucent glass capsule is gone.
- Switch: macOS (Tahoe) proportions, 42 x 24 track with a white 24 x 20 pill thumb (`toggleHeight` 18 -> 24). The ON
  track uses the theme accent (it was a fixed green). Pressed, the thumb stays a white pill and stretches (jelly).
- Glass borders: the search field and other glass controls (button, picker, segmented control, nav pill) had too much
  shine. Search field rim 1.0 -> 0.42 dark / 0.50 light (the base Glass material value), glow 0.30 -> 0.12, thin
  low-opacity borders and a fainter top catch-light.
- Screenshots in `docs/images/components/` regenerated; `*-before*.png` keep the 0.5.2 look for comparison.
