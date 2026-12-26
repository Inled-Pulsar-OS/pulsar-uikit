# Layout: dónde va cada cosa

**Qué vas a entender:** cómo uikit decide el tamaño y la posición de cada widget sin que tú calcules ni un píxel.

## Layout = colocar

El [disposición](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABdisposici%C3%B3n%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[layout|disposición]]--> (en español, "maquetación") es el reparto de sitio dentro de la ventana. Es como colocar libros en una estantería: hay que decidir qué libro va dónde y cuánto espacio ocupa. En uikit casi nunca dices "pon esto en la posición 120, 40". Dices **qué contenedor** lleva a qué cosas y el contenedor reparte el sitio.

## Tres contenedores

Se llaman [VStack](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABVStack%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[vstack|VStack]]-->, [HStack](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABHStack%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[hstack|HStack]]--> y [ZStack](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABZStack%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[zstack|ZStack]]-->:

| Contenedor | Coloca sus hijos... | Imagina |
|---|---|---|
| **VStack** | uno **debajo** de otro | una pila de platos |
| **HStack** | uno **al lado** de otro | libros en fila |
| **ZStack** | uno **encima** de otro | transparencias superpuestas |

Se pueden mezclar: una VStack con una HStack dentro, y dentro otra VStack... así se construye cualquier pantalla.

```
VStack                   HStack                    ZStack
┌───────┐                ┌───┬───┬───┐             ┌───────────┐
│  A    │                │ A │ B │ C │             │ fondo     │
├───────┤                └───┴───┴───┘             │  ┌─────┐  │
│  B    │                                          │  │carta│  │
├───────┤                                          │  └─────┘  │
│  C    │                                          └───────────┘
└───────┘
```

## Los ajustes que más vas a usar

* `.spacing(12)`: hueco entre hijos.
* `.padding(24)`: el [relleno](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABrelleno%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[padding|relleno]]--> es el margen **por dentro** de un widget, como el borde blanco de una foto.
* `Spacer()`: un [Spacer](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABSpacer%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[spacer|Spacer]]--> es un muelle invisible que ocupa todo el hueco libre y empuja a los demás.
* `.flex(n)`: el [flex](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABflex%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[flex|flex]]--> reparte el hueco libre entre hermanos en proporción (1 : 2 : 3...).
* `.width(120)`, `.height(40)`: tamaño fijo. `.fillWidth()`: "crece todo lo que puedas".
* `.align(Alignment::Center)`: dónde se pone el grupo y cómo se alinean los hijos.

Todos son [modificadores](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABmodificador%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[modifier|modificadores]]-->: funciones que devuelven el mismo widget, así que se encadenan (estilo [fluido](https://www.google.com/search?udm=50&q=Quiero%20aprender%20C%2B%2B%20desde%20cero%3A%20expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABAPI%20encadenada%C2%BB%2C%20para%20qu%C3%A9%20sirve%20y%20mu%C3%A9strame%20un%20ejemplo%20m%C3%ADnimo%20comentado%20l%C3%ADnea%20a%20l%C3%ADnea. "Explícamelo con la IA de Google (AI Mode)")<!--[[fluent-api|fluido]]-->): `Label("x").padding(8).background(...).cornerRadius(8)`.

## El código

<!-- example: docs/tutorials/code/c02-layout.cpp -->
```cpp
#include <uikit/uikit.hpp>
using namespace uikit;

// Una cajita de color con texto: nos sirve para "ver" el tamaño que ocupa cada cosa.
static Label box(const char* text, Color color) {
    return Label(text).verbatim().foreground(theme().colors.onAccent).background(color).cornerRadius(8).padding(8, 14);
}

int main() {
    App app("concept-layout", "es.example.ConceptLayout");
    auto& window = app.createWindow({.title = "Layout", .width = 480, .height = 400});
    const auto& c = theme().colors;

    window.setContent(
        VStack({Label("1. A Spacer pushes things apart").secondary(),
                HStack({box("A", c.blue), Spacer(), box("B", c.orange)}),  // el Spacer se come el hueco libre

                Label("2. flex shares the free space 1 : 2").secondary(),
                HStack({box("flex 1", c.green).fillWidth().flex(1), box("flex 2", c.purple).fillWidth().flex(2)}).spacing(8),

                Label("3. Fixed size and padding").secondary(),
                HStack({box("width 120", c.red).width(120), box("padding 20", c.teal).padding(20)}).spacing(8),

                Label("4. A VStack aligned to the centre").secondary(),
                VStack({box("short", c.pink), box("a longer box", c.indigo)}).align(Alignment::Center).fillWidth()})
            .spacing(10)
            .padding(24));
    return app.run();
}
```

![Cuatro filas de cajitas de colores que ilustran Spacer, flex, tamaño fijo y alineación](../../images/tutorials/c02-layout.png)

Fíjate en la fila 1: `A`, un `Spacer()` y `B`. El Spacer se come todo el sitio libre, así que A queda a la izquierda y B a la derecha. En la fila 2, el sitio libre se reparte 1:2 entre las dos cajas verdes y moradas.

## Cómo piensa uikit: dos rondas

Por dentro, el layout son dos preguntas:

1. **Medir** (de hijos a padre): el padre pregunta "¿cuánto espacio quieres?" y cada hijo responde con su tamaño ideal.
2. **Colocar** (de padre a hijos): el padre reparte el espacio real y le dice a cada hijo "tu rectángulo es este".

Como en una mudanza: primero mides cada mueble, luego decides dónde va.

## Puntos, no píxeles

Todas las medidas están en [puntos](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABpunto%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[point|puntos]]-->. Un punto no es un píxel físico: en una pantalla normal 1 punto = 1 píxel, pero en una pantalla de alta densidad ([HiDPI](https://www.google.com/search?udm=50&q=No%20soy%20experto%3A%20%C2%BFqu%C3%A9%20es%20%C2%ABalta%20densidad%20de%20p%C3%ADxeles%C2%BB%20en%20el%20mundo%20de%20las%20aplicaciones%20de%20escritorio%20y%20los%20gr%C3%A1ficos%3F%20Cu%C3%A9ntamelo%20con%20una%20analog%C3%ADa%20sencilla. "Explícamelo con la IA de Google (AI Mode)")<!--[[hidpi|HiDPI]]-->, "Retina") 1 punto = 2 o más píxeles. Así tu ventana mide lo mismo de grande en cualquier pantalla y los textos se ven nítidos. Tú escribes `width(120)` y la librería aplica la [escala](https://www.google.com/search?udm=50&q=No%20soy%20experto%3A%20%C2%BFqu%C3%A9%20es%20%C2%ABfactor%20de%20escala%C2%BB%20en%20el%20mundo%20de%20las%20aplicaciones%20de%20escritorio%20y%20los%20gr%C3%A1ficos%3F%20Cu%C3%A9ntamelo%20con%20una%20analog%C3%ADa%20sencilla. "Explícamelo con la IA de Google (AI Mode)")<!--[[scale|escala]]-->. Para probar: `UIKIT_SCALE=2 ./mi-app`.

## Referencia

[Layout y modificadores](../../layout.md) (inglés).

## Prueba a cambiar

* `flex(2)` por `flex(3)`: la caja morada se hace aún más ancha respecto a la verde.
* En la fila 4, `Alignment::Center` por `Alignment::Trailing`: las cajas se pegan a la derecha.

(Ambas probadas: compilan y arrancan.)

---
[Anterior: árbol de widgets](01-arbol-de-widgets.md) · [Índice](../README.md) · Siguiente: [Estado y eventos](03-estado-y-eventos.md)
