# Traducciones: que tu app hable otros idiomas

**Qué vas a entender:** cómo se traduce una app sin cambiar el código y qué textos NO hay que traducir.

## Las palabras clave

* [i18n](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABi18n%C2%BB%20en%20inform%C3%A1tica%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[i18n|i18n]]--> es la abreviatura de *internationalization*: preparar el programa para varios idiomas (hay 18 letras entre la "i" y la "n").
* La [configuración regional](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABconfiguraci%C3%B3n%20regional%C2%BB%20en%20Linux%20cuando%20desarrollo%20programas%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20los%20comandos%20m%C3%A1s%20b%C3%A1sicos%20de%20ejemplo. "Explícamelo con la IA de Google (AI Mode)")<!--[[locale|configuración regional]]--> (*locale*) es el idioma y país del usuario, como `es_ES` o `fr`.
* [gettext](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABgettext%C2%BB%20en%20Linux%20cuando%20desarrollo%20programas%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20los%20comandos%20m%C3%A1s%20b%C3%A1sicos%20de%20ejemplo. "Explícamelo con la IA de Google (AI Mode)")<!--[[gettext|gettext]]--> es el sistema estándar (de hace décadas) para traducir programas: una lista de pares "texto original → texto traducido".
* Esa lista vive en un archivo de texto, el [archivo `.po`](https://www.google.com/search?udm=50&q=Soy%20principiante%20y%20uso%20Linux%20%28Arch%20o%20Debian%29.%20Expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABarchivo%20po%C2%BB%2C%20para%20qu%C3%A9%20sirve%20al%20programar%20y%20c%C3%B3mo%20se%20usa%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[po-file|archivo `.po`]]-->, que un traductor edita. Se **compila** a un [archivo `.mo`](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20un%20archivo%20.mo%20de%20gettext%2C%20c%C3%B3mo%20se%20crea%20a%20partir%20de%20un%20.po%20con%20msgfmt%20y%20c%C3%B3mo%20lo%20usa%20un%20programa%20en%20Linux. "Explícamelo con la IA de Google (AI Mode)")<!--[[mo-file|archivo `.mo`]]--> (binario, rápido de leer) y el conjunto es el [catálogo](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABcat%C3%A1logo%20de%20traducciones%C2%BB%20en%20Linux%20cuando%20desarrollo%20programas%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20los%20comandos%20m%C3%A1s%20b%C3%A1sicos%20de%20ejemplo. "Explícamelo con la IA de Google (AI Mode)")<!--[[catalogue|catálogo]]-->. Piensa en un diccionario: tú escribes el `.po`, el programa lee el `.mo`.

El inglés es el idioma de origen: el texto en inglés **es** la clave. Si no hay traducción, se muestra tal cual.

## Qué se traduce solo

Los textos que das a un widget al crearlo se traducen automáticamente: `Label("Open")`, `Button("Cancel")`, `Toggle("Wi-Fi")`... no hace falta marcar nada. Por eso el programa de abajo, en español, muestra "Abrir", "Cancelar" y "Configuración" **sin una línea de código distinta**: uikit trae su propio catálogo con las palabras habituales (Open, Cancel, Settings...).

## Qué NO se traduce: `.verbatim()`

Un nombre de archivo, lo que escribe el usuario o un número **no** son frases tuyas: no deben buscarse en el diccionario (¡`holiday-photo.png` no tiene traducción!). Se marcan con `.verbatim()` (literalmente: "tal cual").

## Textos construidos con datos

Para frases que armas con datos hay funciones (`#include <uikit/i18n.hpp>`):

| Función | Para qué |
|---|---|
| `i18n::tr("text")` | traducir un texto construido en el código |
| `i18n::ntr("%d file", "%d files", n)` | elegir el [plural](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABplural%C2%BB%20en%20inform%C3%A1tica%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[plural|plural]]--> correcto: "1 archivo / 3 archivos" (en algunos idiomas hay más formas) |
| `i18n::message("Hello, {name}!", {{"name", n}})` | con huecos con nombre, para que el traductor pueda reordenar la frase |
| `i18n::trc("verbo", "Post")` | distinguir dos significados de la misma palabra |

Reglas: traduce **frases enteras**, nunca trozos pegados ("Hola, " + nombre rompe idiomas con otro orden), y usa huecos con nombre.

## El código

<!-- example: docs/tutorials/code/c09-i18n.cpp -->
```cpp
#include <uikit/uikit.hpp>
#include <cstdio>
using namespace uikit;

int main() {
    App app("concept-i18n", "es.example.ConceptI18n");
    auto& window = app.createWindow({.title = "Translations", .width = 460, .height = 280});

    // Estas palabras ("Open", "Cancel", "Settings") ya vienen traducidas en el catálogo de uikit.
    // Los textos literales de los widgets se traducen solos, sin marcarlos.
    auto buttons = HStack({Button("Open").style(ButtonStyle::Prominent), Button("Cancel"), Button("Settings")}).spacing(8);

    // Un texto que construimos nosotros con datos: lo traducimos con ntr() (plurales) y marcamos .verbatim().
    const int files = 3;
    char count[128];
    std::snprintf(count, sizeof count, i18n::ntr("%d file selected", "%d files selected", files).c_str(), files);

    // Un dato del usuario (un nombre de archivo) NUNCA se traduce: .verbatim().
    auto fileName = Label("holiday-photo.png").verbatim().secondary();

    window.setContent(VStack({Label("Welcome").font(TextStyle::Title1), buttons, Label(count).verbatim(), fileName,
                              Label("Active language: " + i18n::language()).verbatim().tertiary()})
                          .spacing(12)
                          .padding(24));
    return app.run();
}
```

En inglés:

![El programa c09-i18n en inglés](../../images/tutorials/c09-i18n.png)

Con `UIKIT_LANGUAGE=es` (la [variable de entorno](https://www.google.com/search?udm=50&q=Soy%20principiante%20y%20uso%20Linux%20%28Arch%20o%20Debian%29.%20Expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABvariable%20de%20entorno%C2%BB%2C%20para%20qu%C3%A9%20sirve%20al%20programar%20y%20c%C3%B3mo%20se%20usa%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[environment-variable|variable de entorno]]--> que fuerza el idioma):

![El mismo programa en español: los botones dicen Abrir, Cancelar y Configuración](../../images/tutorials/c09-i18n-es.png)

Observa tres cosas: los botones se tradujeron solos; "Welcome" y "3 files selected" **no**, porque esas frases no están en el catálogo de uikit (tendrías que añadirlas al tuyo: abajo); y "holiday-photo.png" no se toca por el `.verbatim()`.

## Traducir tus propias frases

El flujo completo (extraer textos con `xgettext`, crear el `.po` con `msginit`, compilar con `msgfmt`, instalar el `.mo` y usar `i18n::addDomain("miapp")` antes de crear widgets) está explicado con comandos en [Translating your app](../../translating.md) y hay un ejemplo completo en [`docs/examples/i18n.cpp`](../../examples/i18n.cpp) con su `.po` en español.

## Prueba a cambiar

* Arranca con otro idioma: `UIKIT_LANGUAGE=fr ./tutorial-c09-i18n` (los botones dicen Ouvrir, Annuler, Réglages) o `de`. Probado en sesión aislada.
* Cambia `files = 3` a `1`: el programa elige "1 file selected" (en inglés; en idiomas con más plurales, la forma que corresponda).

---
[Anterior: Liquid Glass](08-liquid-glass.md) · [Índice](../README.md)
