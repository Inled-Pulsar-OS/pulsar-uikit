# The widget tree

**What you will understand:** how uikit organises what you see in a [window](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22window%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[window|window]]-->: a tree of pieces that is built once and then modified.

## The idea in one sentence

A uikit window is not a flat picture: it is a **box that contains other boxes**, like a folder contains folders and files. Each piece (a text, a button, a row of pieces) is called a [widget](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22widget%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[widget|widget]]-->. The big box that organises them all is the [widget tree](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22widget%20tree%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[widget-tree|widget tree]]-->.

Think of a family tree: there is a parent, who has children, who may have children of their own. In uikit the "parent" is a container (for example a [VStack](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22VStack%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[vstack|VStack]]-->, which stacks things vertically) and the "children" are what it holds.

```
Window
  └── VStack                      (stacks vertically)
        ├── Label                 ("I am a Label inside a VStack")
        ├── HStack                (lays out horizontally)
        │     ├── Label           ("left")
        │     └── Label           ("right")
        └── Button                ("Change the text")
```

That drawing is exactly the program below. Compare them: every `{ ... }` in the code is a branch of the tree.

## The code

<!-- example: docs/tutorials/code/c01-tree.cpp -->
```cpp
#include <uikit/uikit.hpp>
using namespace uikit;

int main() {
    App app("concept-tree", "es.example.ConceptTree");
    auto& window = app.createWindow({.title = "The widget tree", .width = 420, .height = 200});

    // We keep the Label in a variable: it is our "remote control" to change it later.
    auto title = Label("I am a Label inside a VStack").font(TextStyle::Title3);

    // A button whose callback changes the Label's text (through node()).
    auto button = Button("Change the text").onClick([title] { title.node()->setText("The same Label, new text"); });

    // The branches of the tree: a VStack with three children, one of which is an HStack with two children.
    window.setContent(VStack({title,
                              HStack({Label("left").secondary(), Label("right").secondary()}).spacing(16),
                              button})
                          .spacing(14)
                          .padding(24));
    return app.run();
}
```

The [result](https://www.google.com/search?udm=50&q=I%27m%20learning%20Rust%20from%20scratch.%20What%20is%20%22Result%22%3F%20Explain%20it%20with%20a%20real-life%20analogy%20and%20a%20short%20commented%20example. "Explain it with Google's AI (AI Mode)")<!--[[result-type|result]]--> (this is what you see on start-up):

![The window of program c01-tree: a title, two texts in a row and a button](../../images/tutorials/c01-tree.png)

## "Retained": built once

There are two ways to draw an interface:

* **Rewrite everything each time.** Like a whiteboard you wipe completely and rewrite in full whenever one word changes.
* **Keep it and change only what needs changing.** Like a whiteboard where you erase only the word that changed.

uikit does the second, called **retained** mode: the tree is created once (in `setContent`) and lives as long as the window. When something changes you tell *that* piece what changed (`setText`) and it warns the window that it needs repainting. If nothing changes, the window uses no processor time at all.

## Remote control and television: handles and nodes

Every widget exists in **two forms**, which confuses many people at first:

| Form | Example | Analogy | What it is for |
|---|---|---|---|
| The [handle](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22handle%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[handle|handle]]--> | `Label`, `Button`, `VStack` | the **remote control** | what you write in your code; chain settings: `.font(...)`, `.onClick(...)` |
| The [node](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22node%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[node|node]]--> | `LabelView`, `ButtonView` | the **television** | the real piece: it keeps the state, draws itself and receives events |

The remote and the TV are connected: pressing the remote changes the TV. One node can have several remotes (copies of the handle), and it is destroyed when all of them are let go. That is why copying a handle is cheap and safe: you do not copy the TV, you copy the remote.

When you need something the remote does not have, you ask for the TV with `node()`:

```cpp
title.node()->setText("The same Label, new text");   // fragment: this is how c01 changes the text
```

(`->` means "go inside the object and use this function"; you will see it a lot.)

And [Element](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22element%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[element|Element]]--> just means "anything that can be put inside a container": every handle converts to an `Element` by itself, which is why you can write `VStack({Label("a"), Button("b")})` as is.

## Reference

More technical detail: [Concepts](../../concepts.md) and [Layout](../../layout.md).

## Try changing

Add a separator line between the title and the row: change `HStack({Label("left")...` to `Divider(), HStack({Label("left")...` inside the VStack. Build it and a thin line appears; the tree has one more child. (Tested: it compiles and starts.)

---
[Index](../README.md) · Next: [Layout](02-layout.md)
