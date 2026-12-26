# What is uikit

**What you get from this page:** you will know what uikit is, what you can build with it and how its pieces fit together, without having to know anything beforehand.

[Index](../README.md) · Next: [Install uikit](install.md)

## In one sentence

uikit is a box of ready-made parts for building programs with **windows**: buttons, checkboxes, sliders, text fields, menus, sidebars... You place them and tell them what to do when someone touches them. uikit does the heavy lifting: drawing them nicely, animating them, fitting them to the window size and reacting to the mouse and the keyboard.

It is the **library** (a bundle of reusable code; on Linux it is a [shared library](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22shared%20library%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[shared-library|shared library]]-->) that every Pulsar OS application is made with. That is why they all look and behave the same: they use the same parts.

Think of a box of LEGO. You could manufacture every brick yourself (very slow) or open the box and build the castle. uikit is the box.

## What it looks like

The look is called **[Liquid Glass](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22Liquid%20Glass%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[liquid-glass|Liquid Glass]]-->**: translucent surfaces that blur what is behind them, with a lit edge. And the controls are elastic, like jelly: that is the [jelly](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22jelly%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[jelly|jelly]]--> effect, designed by Angelo Mario Pavia.

This is the **gallery** (`uikit-gallery`), a program made with uikit that shows every part:

![The uikit gallery](../../images/components/gallery-light.png)

And this is a settings form, made with a few lines of code:

![A settings form with switches, a slider and a picker](../../images/components/form.png)

Glass over a colourful background:

![A glass button and an Auto/On/Off selector over a gradient](../../images/components/liquid_glass.png)

And a sidebar, a [toolbar](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22Toolbar%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[toolbar|toolbar]]--> and a split view, the three typical parts of a desktop application:

![A sidebar](../../images/components/sidebar.png)

You can see [every part with a screenshot in the gallery page](../gallery.md).

## What you can build

* A calculator, a unit converter, a to-do list.
* A settings window with switches and sliders.
* A simple audio and video player.
* A file explorer, a system monitor, a notes editor...
* Apps with several windows, menus, dialogs and keyboard shortcuts.
* Things of your own: you can draw anything on a [Canvas](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22Canvas%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[canvas|Canvas]]--> and create your own parts.

This documentation takes you by the hand through eight [mini projects](../tutorials/01-hello-world.md), from "Hello, world" to an app with several windows.

## Which languages it is used from

| Language | How | Where you learn it |
|---|---|---|
| [C++](https://www.google.com/search?udm=50&q=I%20want%20to%20learn%20C%2B%2B%20from%20scratch%3A%20what%20is%20%22C%2B%2B%22%2C%20what%20is%20it%20for%3F%20Show%20me%20a%20minimal%20example%20explained%20line%20by%20line. "Explain it with Google's AI (AI Mode)")<!--[[cpp|C++]]--> | it is uikit's own language; the most complete | the [tutorials](../tutorials/01-hello-world.md) |
| [Python](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22Python%22%20is%20in%20Python%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[python|Python]]--> | a package with nothing to compile (`pulsar_uikit`) | [uikit with Python](../other-languages/python.md) |
| [Rust](https://www.google.com/search?udm=50&q=I%27m%20learning%20Rust%20from%20scratch.%20What%20is%20%22Rust%22%3F%20Explain%20it%20with%20a%20real-life%20analogy%20and%20a%20short%20commented%20example. "Explain it with Google's AI (AI Mode)")<!--[[rust|Rust]]--> | two packages ([crates](https://www.google.com/search?udm=50&q=I%27m%20learning%20Rust%20from%20scratch.%20What%20is%20%22crate%22%3F%20Explain%20it%20with%20a%20real-life%20analogy%20and%20a%20short%20commented%20example. "Explain it with Google's AI (AI Mode)")<!--[[crate|crates]]-->), a safe one and a "raw" one | [uikit with Rust](../other-languages/rust.md) |

Python and Rust do not carry a copy of uikit: underneath they use the same library, through the [C API](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20complete%20beginner%20what%20%22C%20API%22%20is%20in%20C%2B%2B%20programming%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[c-api|C API]]-->. More detail in the [bindings reference](../../bindings/README.md).

## How the pieces fit

A uikit program always has the same shape. From the outside in:

```
 App                      <- the "conductor": exactly one per program
  └─ Window               <- each box with a title and close buttons
      └─ VStack           <- a vertical stack: "put these things one under another"
          ├─ Label        <- a piece of text
          ├─ Slider       <- a slider
          └─ Button       <- a button
```

* The [App](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22application%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[app|App]]--> starts the program and keeps the **event loop** alive.
* A [window](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22window%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[window|window]]--> is a box on the screen. A program can have several.
* Everything inside a window is a [widget](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22widget%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[widget|widget]]--> ("interface part"). They are arranged in a tree: each part can contain other parts. See [The widget tree](../concepts/01-widget-tree.md).
* To decide where each thing goes you use stacks ([VStack](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22VStack%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[vstack|VStack]]--> vertical, [HStack](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22HStack%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[hstack|HStack]]--> horizontal): that is the [layout](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22layout%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[layout|layout]]-->.

The [event loop](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22event%20loop%22%20is%20in%20computing%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[event-loop|event loop]]--> is a waiter who never sits down: it waits, and when someone does something (a click, a key, resizing the window) it deals with it, tells whoever needs to know and goes back to waiting. Each thing that happens is an [event](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22event%22%20mean%3F%20Explain%20it%20in%20plain%20words%2C%20with%20an%20analogy%20and%20a%20short%20example. "Explain it with Google's AI (AI Mode)")<!--[[event|event]]-->. To make your program react you give a button a [callback](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22callback%22%20mean%3F%20Explain%20it%20in%20plain%20words%2C%20with%20an%20analogy%20and%20a%20short%20example. "Explain it with Google's AI (AI Mode)")<!--[[callback|callback]]-->: "when you are pressed, call this".

```
 the user clicks ──► event ──► the button receives it ──► calls your callback
                                                            └─ you change the text of a label
                                                                 └─ the window redraws itself
```

## What you need to know beforehand

Almost nothing. This is the complete list and it takes five minutes to learn:

* A **program** is a text file with instructions that a [compiler](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20using%20Linux%20%28Arch%20or%20Debian%29.%20Explain%20what%20%22compiler%22%20is%2C%20what%20it%20is%20for%20when%20programming%20and%20how%20it%20is%20used%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[compiler|compiler]]--> turns into something the computer can run.
* A [variable](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22variable%22%20mean%20in%20C%2B%2B%3F%20Explain%20it%20step%20by%20step%2C%20with%20a%20real-life%20analogy%20and%20a%20short%20code%20example. "Explain it with Google's AI (AI Mode)")<!--[[variable|variable]]--> is a named box where you keep a piece of data (`int lives = 3;`).
* A [function](https://www.google.com/search?udm=50&q=I%20want%20to%20learn%20C%2B%2B%20from%20scratch%3A%20what%20is%20%22function%22%2C%20what%20is%20it%20for%3F%20Show%20me%20a%20minimal%20example%20explained%20line%20by%20line. "Explain it with Google's AI (AI Mode)")<!--[[function|function]]--> is a named piece of code that you can call as many times as you want.
* You need to be able to open a [terminal](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20using%20Linux%20%28Arch%20or%20Debian%29.%20Explain%20what%20%22terminal%22%20is%2C%20what%20it%20is%20for%20when%20programming%20and%20how%20it%20is%20used%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[terminal|terminal]]--> and type a command. We explain it in [Install uikit](install.md).

Every technical word in these pages is a link: clicking it opens **Google AI Mode** with a ready-made question asking it to explain the word to a beginner. They are also all in the [glossary](../glossary.md) with a short definition that needs no internet.

If you use an AI to program, these pages are good allies: they give you the vocabulary to understand what it returns and to ask for what you want better.

## Next step

[Install uikit](install.md) and, right after, [your first app](first-app.md).
