# El árbol de widgets

**Qué vas a entender:** cómo uikit organiza lo que ves en una [ventana](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABventana%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[window|ventana]]-->: un árbol de piezas que se construye una vez y se va modificando.

## La idea en una frase

Una ventana de uikit no es un dibujo plano: es una **caja que contiene otras cajas**, igual que una carpeta contiene carpetas y archivos. Cada pieza (un texto, un botón, una fila de piezas) se llama [widget](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABwidget%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[widget|widget]]-->. Y la caja grande que los organiza todos se llama [árbol de widgets](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%AB%C3%A1rbol%20de%20widgets%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[widget-tree|árbol de widgets]]-->.

Piensa en un árbol genealógico: hay un padre, que tiene hijos, que a su vez pueden tener hijos. En uikit el "padre" es un contenedor (por ejemplo una [VStack](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABVStack%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[vstack|VStack]]-->, que apila cosas en vertical) y los "hijos" son lo que lleva dentro.

```
Ventana
  └── VStack                      (apila en vertical)
        ├── Label                 ("Soy un Label dentro de una VStack")
        ├── HStack                (pone en horizontal)
        │     ├── Label           ("left")
        │     └── Label           ("right")
        └── Button                ("Change the text")
```

Ese dibujo es exactamente el programa de abajo. Compáralos: cada `{ ... }` del código es una rama del árbol.

## El código

<!-- example: docs/tutorials/code/c01-tree.cpp -->
```cpp
#include <uikit/uikit.hpp>
using namespace uikit;

int main() {
    App app("concept-tree", "es.example.ConceptTree");
    auto& window = app.createWindow({.title = "The widget tree", .width = 420, .height = 200});

    // Guardamos el Label en una variable: es nuestro "mando a distancia" para cambiarlo luego.
    auto title = Label("I am a Label inside a VStack").font(TextStyle::Title3);

    // Un botón cuyo callback cambia el texto del Label (a través de node()).
    auto button = Button("Change the text").onClick([title] { title.node()->setText("The same Label, new text"); });

    // Las ramas del árbol: una VStack con tres hijos, y uno de ellos es otra HStack con dos hijos.
    window.setContent(VStack({title,
                              HStack({Label("left").secondary(), Label("right").secondary()}).spacing(16),
                              button})
                          .spacing(14)
                          .padding(24));
    return app.run();
}
```

Resultado (se ve así al arrancar):

![La ventana del programa c01-tree: un título, dos textos en fila y un botón](../../images/tutorials/c01-tree.png)

## "Retenido": se construye una vez

Hay dos formas de dibujar una interfaz:

* **Reescribirlo todo cada vez.** Como una pizarra que borras entera y vuelves a escribir completa cada vez que cambia una palabra.
* **Conservarlo y cambiar solo lo que toca.** Como una pizarra en la que solo borras la palabra que cambia.

uikit hace lo segundo y se llama modo **retenido**: el árbol se crea una vez (en `setContent`) y vive mientras la ventana exista. Cuando algo cambia, tú le dices a *esa* pieza qué cambió (`setText`) y la pieza avisa de que hay que repintarla. Si no cambia nada, la ventana no gasta nada de procesador.

## Mando a distancia y televisor: handles y nodos

Cada widget existe en **dos formas**, y esto confunde mucho al principio:

| Forma | Ejemplo | Analogía | Para qué sirve |
|---|---|---|---|
| El [asa (handle)](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABasa%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[handle|asa (handle)]]--> | `Label`, `Button`, `VStack` | el **mando a distancia** | lo que escribes en tu código; encadena ajustes: `.font(...)`, `.onClick(...)` |
| El [nodo](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABnodo%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[node|nodo]]--> | `LabelView`, `ButtonView` | la **televisión** | la pieza real: guarda el estado, se dibuja y recibe eventos |

El mando y la tele están conectados: tocar el mando cambia la tele. Un mismo nodo puede tener varios mandos (copias del asa), y se destruye cuando se sueltan todos. Por eso copiar un asa es barato y seguro: no copias la tele, copias el mando.

Cuando necesitas algo que el mando no tiene, pides la tele con `node()`:

```cpp
title.node()->setText("The same Label, new text");   // fragmento: así cambia c01 el texto
```

(`->` significa "entra en el objeto y usa esta función"; lo verás mucho.)

Y la palabra [Element](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABelemento%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[element|Element]]--> es solo "cualquier cosa que se pueda meter dentro de un contenedor": todos los asas se convierten solos en `Element`, por eso puedes escribir `VStack({Label("a"), Button("b")})` sin más.

## Referencia

Más detalle técnico (en inglés): [Concepts](../../concepts.md) y [Layout](../../layout.md).

## Prueba a cambiar

Añade una línea separadora entre el título y la fila: cambia `HStack({Label("left")...` por `Divider(), HStack({Label("left")...` dentro de la VStack. Compila y mira cómo aparece una raya; el árbol tiene ahora un hijo más. (Probado: compila y arranca.)

---
[Índice](../README.md) · Siguiente: [Layout](02-layout.md)
