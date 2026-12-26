# Events and input

> Reference page. New to programming? Start with the [beginner path](en/README.md) (English) or the [ruta para principiantes](es/README.md) (español); every technical word links to the [glossary](en/glossary.md).

## Who receives what

* **Pointer events** go to the deepest [widget](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22widget%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[widget|widget]]--> under the pointer (`Widget::hitTest`). A widget that returns `true`
  from `onPointerDown` keeps the pointer until the button is released (`onPointerMove` and `onPointerUp` are
  delivered to it even outside its frame).
* **Scroll** (`onScroll`) goes to the widget under the pointer and bubbles up while handlers return `false`
  (scroll chaining).
* **Keyboard** events go to the focused widget; if no widget [handles](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22handle%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[handle|handles]]--> the key, `Window::onKey` gets it
  (app-wide shortcuts). Return `true` to consume.
* **Text input** (`onTextInput`, `onTextEditing` for input-method composition) goes to the focused widget that
  announced text input (a `TextField`).

## Event structs (`<uikit/events.hpp>`)

| Struct | Fields |
|---|---|
| `PointerEvent` | `position` (window points), `button` (`MouseButton::Left/Middle/Right`), `clickCount` (2 = double click), `modifiers` |
| `ScrollEvent` | `position`, `delta` (points; positive y scrolls towards the end), `precise` (touchpad) , `modifiers`, `phase`, `reportsEnd` |
| `MagnifyEvent` | `position`, `scale` (change since the last event, >1 zooms in) |
| `KeyEvent` | `key` (`Key::A…Z`, `Num0…9`, `F1…F12`, arrows, `Enter`, `Escape`, …), `modifiers`, `repeat`; helpers `shift()`, `primary()`, `alt()` |
| `TextInputEvent` | `text` (UTF-8) |

`Modifiers` is a bit set (`Shift`, `Ctrl`, `Alt`, `Super`); combine with `|` and test with `hasModifier(set, m)`.
`KeyEvent::primary()` is true for the main shortcut [modifier](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22modifier%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[modifier|modifier]]-->: **Ctrl** on Linux. (With Pulsar OS's macOS-style key
remap the desktop swaps Super and Ctrl before the app sees the keys, so `primary()` is the physical Cmd key there.)

## Shortcuts

```cpp
window.onKey([&](const KeyEvent& e) {
    if (e.primary() && e.key == Key::N) { newDocument(); return true; }
    if (e.key == Key::Escape)           { window.close(); return true; }
    return false;                        // not ours: let the default handling continue
});
```

Menus show shortcuts as text only (`MenuItem::withShortcut("Ctrl+N")`): you handle the key yourself, as above.

## Focus

Controls (`ControlView` subclasses: button, toggle, slider, text field, segmented control, picker…) accept keyboard
focus. Tab moves between them; the focus ring is drawn only for keyboard focus, as on macOS. Text fields take focus
on click. `Widget::isFocused()` and `host()->setFocus(widget, visible)` query and change it; `isEnabled()` is false
for disabled widgets and their descendants, which then ignore all input.

## Cursors

`Widget::setCursor(CursorShape::PointingHand)` sets the cursor shown over a widget (it inherits from the parent);
controls pick sensible ones themselves. Shapes: `Arrow, IBeam, PointingHand, ResizeHorizontal, ResizeVertical,
NotAllowed, Crosshair, Move, ResizeNWSE, ResizeNESW`.

## Drag and drop

* Drop **files into** your window: `window.onFilesDropped([](const std::vector<std::string>& paths) {...})`, or
  `onFilesDroppedAt(fn(paths, Point))` when the target depends on the drop position. The window draws the drop
  highlight itself.
* Drag **files out of** your window to other apps ([Wayland](https://www.google.com/search?udm=50&q=I%27m%20not%20an%20expert%3A%20what%20is%20%22Wayland%22%20in%20the%20world%20of%20desktop%20applications%20and%20graphics%3F%20Tell%20me%20with%20a%20simple%20analogy. "Explain it with Google's AI (AI Mode)")<!--[[wayland|Wayland]]-->): from `onPointerMove`, while the button is held, call
  `host()->startFileDrag(paths)`; it returns `false` where the platform cannot do it. Files uses this.
* Reordering rows inside a `Sidebar`: `SidebarView::setOnMoveItem`.

## Handling events in a custom widget

Override the virtuals you need (`onPointerDown/Move/Up`, `onKeyDown`, `onScroll`, `onTextInput`,
`onHoverChanged`, `onFocusChanged`, `onThemeChanged`…). Return `true` from a handler to say "handled". A widget
that handles clicks should return `true` from `isInteractive()` (so title-bar drag regions do not swallow them); one
that wants keyboard focus returns `true` from `acceptsFocus()`.
Details and an example are in [custom widgets](drawing.md).

## Canvas callbacks

For one-off interaction you do not need a subclass: `Canvas(...).onClick(fn(Point))`, `.onDrag(fn(Point))`,
`.onHover(fn(Point))` give positions relative to the canvas.

```cpp
auto pad = Canvas(draw).onDrag([](Point p) { /* p.x, p.y inside the canvas */ });
```
