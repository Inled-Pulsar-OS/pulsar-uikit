# Gallery: see how each thing looks

**What you get from this page:** a quick look at every uikit part with its real appearance, so you know what exists before you code it.

[Index](README.md)

The screenshots come from uikit's own gallery (`uikit-gallery`), an application made with uikit that shows each part live, with its code. If your browser is in dark mode you will see the dark version. Each entry links to the part's technical reference.

## How to run the gallery

The gallery is **not** in the `pulsar-uikit` package: you have to build it with `-DUIKIT_BUILD_APPS=ON` (explained in [Install uikit](start/install.md#3-configure-and-build)). Then, from the repository folder:

```sh
./build/applications/component_gallery/uikit-gallery
```

A window opens with all the pages, a search box and buttons to switch between light and dark, the accent colour and jelly. To see one particular page: `uikit-gallery --page button`. The list of pages: `uikit-gallery --list-pages`.

**Without opening windows on your desktop** (to save a screenshot of a page), inside an isolated session with a virtual screen:

```sh
tests/isolated-session.sh ./build/applications/component_gallery/uikit-gallery --page toggle --screenshot toggle.png
```

Useful options: `--appearance dark`, `--accent purple`, `--lang es`, `--size 900x600`, `--bare` (only the page, without the gallery frame). This is how the images on this page are made (`tools/gallery-screenshots.sh`).

![The uikit gallery](../images/components/gallery-light.png)

## Controls

### Button

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/button-dark.png"><img alt="Button" src="../images/components/button.png" width="420"></picture>

What you press to make something happen. It has several styles: normal, prominent, borderless, destructive and glass.

Technical reference: [button](../components/button.md)

### Slider

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/slider-dark.png"><img alt="Slider" src="../images/components/slider.png" width="420"></picture>

To choose a number by dragging a handle along a bar, like a volume.

Technical reference: [slider](../components/slider.md)

### Progress bar

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/progress_bar-dark.png"><img alt="Progress bar" src="../images/components/progress_bar.png" width="420"></picture>

A [progress bar](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22ProgressBar%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[progress-bar|progress bar]]--> shows how much is left of a task, or spins endlessly when nobody knows how long it takes.

Technical reference: [progress_bar](../components/progress_bar.md)

## Text and input

### Label

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/label-dark.png"><img alt="Label" src="../images/components/label.png" width="420"></picture>

Text that is shown and not edited: titles, explanations, results. It has a scale of sizes.

Technical reference: [label](../components/label.md)

### Text field

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/text_field-dark.png"><img alt="Text field" src="../images/components/text_field.png" width="420"></picture>

A box where the user types: a name, a search, a password.

Technical reference: [text_field](../components/text_field.md)

## Selection

### Toggle

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/toggle-dark.png"><img alt="Toggle" src="../images/components/toggle.png" width="420"></picture>

An on/off switch with an elastic knob.

Technical reference: [toggle](../components/toggle.md)

### Checkbox

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/checkbox-dark.png"><img alt="Checkbox" src="../images/components/checkbox.png" width="420"></picture>

Tick or untick an option, for example "I accept the terms".

Technical reference: [checkbox](../components/checkbox.md)

### Segmented control

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/segmented_control-dark.png"><img alt="Segmented control" src="../images/components/segmented_control.png" width="420"></picture>

Several joined options from which you pick one: Day / Week / Month.

Technical reference: [segmented_control](../components/segmented_control.md)

### Picker

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/picker-dark.png"><img alt="Picker" src="../images/components/picker.png" width="420"></picture>

A pop-up list for when there are more options than a segmented control can show.

## Navigation

### Sidebar

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/sidebar-dark.png"><img alt="Sidebar" src="../images/components/sidebar.png" width="420"></picture>

The list of sections on the left of many apps; the glass runs under the window buttons.

Technical reference: [sidebar](../components/sidebar.md)

### Split view

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/split_view-dark.png"><img alt="Split view" src="../images/components/split_view.png" width="420"></picture>

Splits the window into areas (for example sidebar and content) with a draggable divider.

Technical reference: [split_view](../components/split_view.md)

### Toolbar

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/toolbar-dark.png"><img alt="Toolbar" src="../images/components/toolbar.png" width="420"></picture>

The buttons at the top of the window, built into the title bar.

Technical reference: [toolbar](../components/toolbar.md)

### Back and forward

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/nav_pill-dark.png"><img alt="Back and forward" src="../images/components/nav_pill.png" width="420"></picture>

The pill with the history arrows, the same in every app.

Technical reference: [toolbar](../components/toolbar.md)

## Containers and layout

### Stacks and spacers

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/stacks-dark.png"><img alt="Stacks and spacers" src="../images/components/stacks.png" width="420"></picture>

Put things in a row or a column, and push them apart with flexible spaces.

Technical reference: [layout](../layout.md)

### Modifiers

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/modifiers-dark.png"><img alt="Modifiers" src="../images/components/modifiers.png" width="420"></picture>

The chain of tweaks any widget accepts: padding, size, background, corners, tooltip...

Technical reference: [layout](../layout.md)

### Custom layout

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/flow_layout-dark.png"><img alt="Custom layout" src="../images/components/flow_layout.png" width="420"></picture>

When stacks are not enough you write your own container; this one wraps tags into rows.

Technical reference: [drawing](../drawing.md)

### Scroll view

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/scroll_view-dark.png"><img alt="Scroll view" src="../images/components/scroll_view.png" width="420"></picture>

Shows content longer than the window and lets you scroll it, with momentum and bounce.

Technical reference: [scroll_view](../components/scroll_view.md)

### Form

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/form-dark.png"><img alt="Form" src="../images/components/form.png" width="420"></picture>

Sections of rows with a title and a control on the right, like System Settings.

Technical reference: [form](../components/form.md)

### Image

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/image-dark.png"><img alt="Image" src="../images/components/image.png" width="420"></picture>

Shows an image from a file or from memory.

Technical reference: [image](../components/image.md)

## Menus and popovers

### Menu

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/menu-dark.png"><img alt="Menu" src="../images/components/menu.png" width="420"></picture>

A list of actions that appears when you press a button.

Technical reference: [menu](../components/menu.md)

### Context menu

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/context_menu-dark.png"><img alt="Context menu" src="../images/components/context_menu.png" width="420"></picture>

The menu that appears when you right-click something.

Technical reference: [menu](../components/menu.md)

### Popover

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/popover-dark.png"><img alt="Popover" src="../images/components/popover.png" width="420"></picture>

A [popover](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22Popover%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[popover|popover]]--> is a small floating window with content, anchored to a button.

Technical reference: [popover](../components/popover.md)

### Tooltip

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/tooltip-dark.png"><img alt="Tooltip" src="../images/components/tooltip.png" width="420"></picture>

The help text that appears when you rest the pointer on a control.

Technical reference: [layout](../layout.md)

## Windows and dialogs

### Windows

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/windows-dark.png"><img alt="Windows" src="../images/components/windows.png" width="420"></picture>

Create and manage windows: title, size, closing, several at once.

Technical reference: [windows](../windows.md)

### Dialog window

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/dialog_window-dark.png"><img alt="Dialog window" src="../images/components/dialog_window.png" width="420"></picture>

A window without a title bar for alerts and quick questions.

Technical reference: [windows](../windows.md)

### File pickers

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/file_pickers-dark.png"><img alt="File pickers" src="../images/components/file_pickers.png" width="420"></picture>

Let the user choose files or a folder with the system dialog.

Technical reference: [windows](../windows.md)

## Icons

### Icons

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/icons-dark.png"><img alt="Icons" src="../images/components/icons.png" width="420"></picture>

Hundreds of built-in icons that change colour with the theme.

Technical reference: [icons](../icons.md)

### Application icons

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/app_icons-dark.png"><img alt="Application icons" src="../images/components/app_icons.png" width="420"></picture>

The real icon of an installed app, as the desktop shows it.

Technical reference: [icons](../icons.md)

## Colour and theme

### Theme colours

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/theme_colors-dark.png"><img alt="Theme colours" src="../images/components/theme_colors.png" width="420"></picture>

The palette of named colours that switches by itself between light and dark.

Technical reference: [theming](../theming.md)

### Appearance settings

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/appearance_settings-dark.png"><img alt="Appearance settings" src="../images/components/appearance_settings.png" width="420"></picture>

A ready-made block for the user to choose automatic, light or dark and an accent colour.

Technical reference: [appearance_settings](../components/appearance_settings.md)

### Type scale

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/type_scale-dark.png"><img alt="Type scale" src="../images/components/type_scale.png" width="420"></picture>

The predefined text sizes, from giant title to caption.

Technical reference: [theming](../theming.md)

### Fonts

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/fonts-dark.png"><img alt="Fonts" src="../images/components/fonts.png" width="420"></picture>

Use other system fonts or your own font files.

Technical reference: [theming](../theming.md)

## Animation and jelly

### Animation

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/animation-dark.png"><img alt="Animation" src="../images/components/animation.png" width="420"></picture>

Move and change things smoothly from one value to another.

Technical reference: [animation](../animation.md)

### Jelly

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/jelly-dark.png"><img alt="Jelly" src="../images/components/jelly.png" width="420"></picture>

The jelly effect: controls squash and wobble back. Designed by Angelo Mario Pavia.

Technical reference: [jelly](../jelly.md)

## Liquid Glass

### Materials

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/materials-dark.png"><img alt="Materials" src="../images/components/materials.png" width="420"></picture>

The blurred, tinted glass that separates floating things from the content below.

Technical reference: [liquid-glass](../liquid-glass.md)

### Liquid Glass

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/liquid_glass-dark.png"><img alt="Liquid Glass" src="../images/components/liquid_glass.png" width="420"></picture>

Lensing, a lit rim and a touch of dispersion; it can be switched on or off.

Technical reference: [liquid-glass](../liquid-glass.md)

## Custom drawing

### Canvas

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/canvas-dark.png"><img alt="Canvas" src="../images/components/canvas.png" width="420"></picture>

An area where you draw anything with lines, shapes and colours.

Technical reference: [drawing](../drawing.md)

### Custom widget

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/custom_widget-dark.png"><img alt="Custom widget" src="../images/components/custom_widget.png" width="420"></picture>

Create a new reusable control that measures, draws and reacts.

Technical reference: [drawing](../drawing.md)

## Media

### Media player

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/media_player-dark.png"><img alt="Media player" src="../images/components/media_player.png" width="420"></picture>

Play video and audio from a file.

Technical reference: [media](../media.md)

### Audio output

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/audio_output-dark.png"><img alt="Audio output" src="../images/components/audio_output.png" width="420"></picture>

Send sound you generate to the speakers.

Technical reference: [media](../media.md)

## Input and events

### Keyboard shortcuts

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/shortcuts-dark.png"><img alt="Keyboard shortcuts" src="../images/components/shortcuts.png" width="420"></picture>

React to combinations such as Ctrl+N.

Technical reference: [events](../events.md)

### Cursors

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/cursors-dark.png"><img alt="Cursors" src="../images/components/cursors.png" width="420"></picture>

Change the pointer shape over an area: hand, text, resize arrows...

Technical reference: [events](../events.md)

### Drag and drop

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/drag_drop-dark.png"><img alt="Drag and drop" src="../images/components/drag_drop.png" width="420"></picture>

Drop files on your window, or drag them out.

Technical reference: [events](../events.md)

### Pointer events

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/pointer_events-dark.png"><img alt="Pointer events" src="../images/components/pointer_events.png" width="420"></picture>

See exactly what a widget receives: position, buttons, clicks, wheel.

Technical reference: [events](../events.md)

## Services

### Saved settings

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/settings-dark.png"><img alt="Saved settings" src="../images/components/settings.png" width="420"></picture>

Remember small preferences between runs.

Technical reference: [windows](../windows.md)

### Translations

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/i18n-dark.png"><img alt="Translations" src="../images/components/i18n.png" width="420"></picture>

An app shown in the user's language.

Technical reference: [translating](../translating.md)

### JSON reader

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/json-dark.png"><img alt="JSON reader" src="../images/components/json.png" width="420"></picture>

A simple JSON reader for tool output and service answers.

Technical reference: [services](../services.md)

---

Next: [the tutorials](tutorials/01-hello-world.md), where you use these parts.
