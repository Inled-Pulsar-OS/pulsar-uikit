# Translations: making your app speak other languages

**What you will understand:** how an app is translated without changing its code and which texts must NOT be translated.

## The key words

* [i18n](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22i18n%22%20is%20in%20computing%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[i18n|i18n]]--> is short for *internationalization*: preparing the program for several languages (there are 18 letters between the "i" and the "n").
* The [locale](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22locale%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[locale|locale]]--> is the user's language and country, like `es_ES` or `fr`.
* [gettext](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22gettext%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[gettext|gettext]]--> is the standard system (decades old) for translating programs: a list of pairs "original text → translated text".
* That list lives in a text file, the [`.po` file](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20using%20Linux%20%28Arch%20or%20Debian%29.%20Explain%20what%20%22po%20file%22%20is%2C%20what%20it%20is%20for%20when%20programming%20and%20how%20it%20is%20used%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[po-file|`.po` file]]-->, which a translator edits. It is **compiled** into a [`.mo` file](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20a%20gettext%20.mo%20file%20is%2C%20how%20it%20is%20made%20from%20a%20.po%20file%20with%20msgfmt%2C%20and%20how%20a%20program%20on%20Linux%20uses%20it. "Explain it with Google's AI (AI Mode)")<!--[[mo-file|`.mo` file]]--> (binary, fast to read) and the whole is the [translation catalogue](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22translation%20catalogue%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[catalogue|translation catalogue]]-->. Think of a dictionary: you write the `.po`, the program reads the `.mo`.

English is the source language: the English text **is** the key. If there is no translation it is shown as written.

## What is translated by itself

Texts you give a widget when you create it are translated automatically: `Label("Open")`, `Button("Cancel")`, `Toggle("Wi-Fi")`... no marker needed. That is why the program below, in Spanish, shows "Abrir", "Cancelar" and "Configuración" **without a single line of different code**: uikit ships its own catalogue with the usual words (Open, Cancel, Settings...).

## What is NOT translated: `.verbatim()`

A file name, what the user types or a number are **not** sentences of yours: they must not be looked up in the dictionary (`holiday-photo.png` has no translation!). They are marked with `.verbatim()` (literally: "as is").

## Texts built from data

For sentences you assemble from data there are functions (`#include <uikit/i18n.hpp>`):

| Function | What for |
|---|---|
| `i18n::tr("text")` | translate a text built in code |
| `i18n::ntr("%d file", "%d files", n)` | pick the right [plural](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22plural%22%20is%20in%20computing%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[plural|plural]]-->: "1 file / 3 files" (some languages have more forms) |
| `i18n::message("Hello, {name}!", {{"name", n}})` | with named slots, so the translator can reorder the sentence |
| `i18n::trc("verb", "Post")` | tell apart two meanings of the same word |

Rules: translate **whole sentences**, never glued pieces ("Hello, " + name breaks languages with another order), and use named slots.

## The code

<!-- example: docs/tutorials/code/c09-i18n.cpp -->
```cpp
#include <uikit/uikit.hpp>
#include <cstdio>
using namespace uikit;

int main() {
    App app("concept-i18n", "es.example.ConceptI18n");
    auto& window = app.createWindow({.title = "Translations", .width = 460, .height = 280});

    // These words ("Open", "Cancel", "Settings") already come translated in uikit's catalogue.
    // Literal texts given to widgets are translated by themselves, with no marker.
    auto buttons = HStack({Button("Open").style(ButtonStyle::Prominent), Button("Cancel"), Button("Settings")}).spacing(8);

    // A text we build from data: we translate it with ntr() (plurals) and mark it .verbatim().
    const int files = 3;
    char count[128];
    std::snprintf(count, sizeof count, i18n::ntr("%d file selected", "%d files selected", files).c_str(), files);

    // User data (a file name) is NEVER translated: .verbatim().
    auto fileName = Label("holiday-photo.png").verbatim().secondary();

    window.setContent(VStack({Label("Welcome").font(TextStyle::Title1), buttons, Label(count).verbatim(), fileName,
                              Label("Active language: " + i18n::language()).verbatim().tertiary()})
                          .spacing(12)
                          .padding(24));
    return app.run();
}
```

In English:

![Program c09-i18n in English](../../images/tutorials/c09-i18n.png)

With `UIKIT_LANGUAGE=es` (the [environment variable](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20using%20Linux%20%28Arch%20or%20Debian%29.%20Explain%20what%20%22environment%20variable%22%20is%2C%20what%20it%20is%20for%20when%20programming%20and%20how%20it%20is%20used%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[environment-variable|environment variable]]--> that forces the language):

![The same program in Spanish: the buttons say Abrir, Cancelar and Configuración](../../images/tutorials/c09-i18n-es.png)

Notice three things: the buttons translated themselves; "Welcome" and "3 files selected" did **not**, because those sentences are not in uikit's catalogue (you would add them to your own: below); and "holiday-photo.png" is untouched thanks to `.verbatim()`.

## Translating your own sentences

The full workflow (extract texts with `xgettext`, create the `.po` with `msginit`, compile with `msgfmt`, install the `.mo` and call `i18n::addDomain("myapp")` before creating widgets) is explained with commands in [Translating your app](../../translating.md), and there is a complete example in [`docs/examples/i18n.cpp`](../../examples/i18n.cpp) with its Spanish `.po`.

## Try changing

* Start with another language: `UIKIT_LANGUAGE=fr ./tutorial-c09-i18n` (the buttons say Ouvrir, Annuler, Réglages) or `de`. Tested in an isolated session.
* Change `files = 3` to `1`: the program picks "1 file selected" (in English; in languages with more plurals, whichever form applies).

---
[Previous: Liquid Glass](08-liquid-glass.md) · [Index](../README.md)
