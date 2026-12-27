# Changelog

## 0.5.7

Icons for the Files viewer toolbar.

- `Icon::Refresh` (Ionicons `refresh-outline`, a clockwise circular arrow), `Icon::ArrowUndo`, `Icon::ArrowRedo` and
  `Icon::SwapHorizontal` (Ionicons `arrow-undo-outline`, `arrow-redo-outline`, `swap-horizontal-outline`). Appended to
  `enum class Icon` (values 114 to 117), so existing values do not change; the C enum, the name table and the Python and
  Rust bindings are regenerated (`tools/gen_c_icons.py`). Version unified to 0.5.7 (0.5.6 was a packaging rebuild).

## 0.5.5

Tooltips that actually appear, and a crop icon.

- Fix: a tooltip is shown 0.9 s after the pointer rests on a widget, but `Window::render()` cleared the wake-up that the
  pointer move had scheduled. Any frame drawn during the delay (the hover animation of a button always is) lost it, and
  the tooltip only appeared after some unrelated repaint, so on a quiet window it never showed. `drawTooltip` now
  schedules the frame again until the delay has passed.
- `Icon::Crop` (Ionicons `crop-outline`, also the filled variant): the two crossed corners of the classic crop tool.
  Appended to `enum class Icon` (value 113), so existing values do not change; the C enum, the name table and the Python
  and Rust bindings are regenerated (`tools/gen_c_icons.py`). Version unified to 0.5.5 in CMake, PKGBUILD,
  DEBIAN/control, README, the bindings and the docs.

## 0.5.4

The glass thumb of gtk-jelly, restored without changing the shape. Version unified to 0.5.4 in CMake, PKGBUILD,
DEBIAN/control, README, the Python and Rust bindings and the docs. `SliderView` and `ToggleView` gained members, so
dependents that inline them must be rebuilt.

- Slider and switch: while held or dragged, the white pill thumb grows and turns into a lens of glass of the same
  pill shape (`Material::Knob`, a little more body and a crisper rim), over the track and whatever is behind. On
  release it cross-fades back to opaque white (0.16 s ease-out, both ways). Jelly stretch is kept when jelly is on;
  with reduce-motion the swap is instant but the glass still shows while held; with reduce-transparency the lens is a
  solid pill. Trough clicks on the slider show it too.
- `SliderView::holdForTesting()`, `ToggleView::holdForTesting()` and `thumbGlass()` / `knobGlass()`: hook and probe for
  tests and captures. The gallery has `--hold [--release-after <s>]` to render sliders and switches in the held state.
- Same pattern, not changed: the segmented-control selection (already a `Material::Knob` lens that reacts to
  pressing). `Stepper` and `RangeSlider` do not exist in this version.
- Screenshots of slider and toggle regenerated (`*-held*.png` show the held state).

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
