# Qué es uikit

**Lo que te llevas de esta página:** saber qué es uikit, qué puedes construir con él y cómo encajan sus piezas, sin necesidad de saber nada antes.

[Índice](../README.md) · Siguiente: [Instalar uikit](instalar.md)

## En una frase

uikit es una caja de piezas ya hechas para construir programas con **ventanas**: botones, casillas, deslizadores, campos de texto, menús, [barras laterales](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABSidebar%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[sidebar|barras laterales]]-->... Tú las colocas y le dices qué hacer cuando alguien las toca. uikit se ocupa del trabajo pesado: dibujarlas bonitas, animarlas, ajustarlas al tamaño de la ventana y reaccionar al ratón y al teclado.

Es la **biblioteca** (el conjunto de código reutilizable; en Linux se llama [librería compartida](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABlibrer%C3%ADa%20compartida%C2%BB%20en%20Linux%20cuando%20desarrollo%20programas%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20los%20comandos%20m%C3%A1s%20b%C3%A1sicos%20de%20ejemplo. "Explícamelo con la IA de Google (AI Mode)")<!--[[shared-library|librería compartida]]-->) con la que están hechas las aplicaciones de Pulsar OS, el sistema operativo de Inled Group. Por eso todas se ven y se comportan igual: usan las mismas piezas.

Piensa en una caja de LEGO. Puedes fabricar cada ladrillo tú mismo (muy lento) o abrir la caja y construir el castillo. uikit es la caja.

## Cómo se ve

El aspecto se llama **[Liquid Glass](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABLiquid%20Glass%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[liquid-glass|Liquid Glass]]-->** ("cristal líquido"): superficies translúcidas que difuminan lo que hay detrás, con un borde de luz. Y los controles son elásticos, como gelatina: es el efecto [jelly](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABjelly%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[jelly|jelly]]-->, diseñado por Angelo Mario Pavia.

Esta es la **galería** (`uikit-gallery`), un programa hecho con uikit que enseña todas las piezas:

![La galería de uikit](../../images/components/gallery-light.png)

Y esto es un formulario de ajustes, hecho con unas pocas líneas:

![Un formulario de ajustes con interruptores, un deslizador y un selector](../../images/components/form.png)

El cristal sobre un fondo de colores:

![Botón de cristal y selector Auto/On/Off sobre un degradado](../../images/components/liquid_glass.png)

Y una barra lateral, una [barra de herramientas](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABToolbar%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[toolbar|barra de herramientas]]--> y una vista dividida, las tres piezas típicas de una aplicación de escritorio:

![Una barra lateral](../../images/components/sidebar.png)

Tienes [todas las piezas con captura en la galería](../galeria.md).

## Qué puedes construir

* Una calculadora, un conversor de unidades, una lista de tareas.
* Una ventana de ajustes con interruptores y deslizadores.
* Un reproductor de audio y vídeo sencillo.
* Un explorador de archivos, un monitor del sistema, un editor de notas...
* Apps con varias ventanas, menús, diálogos y atajos de teclado.
* Cosas tuyas: puedes dibujar lo que quieras sobre un [lienzo](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABCanvas%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[canvas|lienzo]]--> y crear tus propias piezas.

Esta documentación te lleva de la mano con ocho [mini proyectos](../tutoriales/01-hola-mundo.md), del "Hola, mundo" a una app con varias ventanas.

## En qué lenguajes se usa

| Lenguaje | Cómo | Dónde lo aprendes |
|---|---|---|
| [C++](https://www.google.com/search?udm=50&q=Quiero%20aprender%20C%2B%2B%20desde%20cero%3A%20expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABC%2B%2B%C2%BB%2C%20para%20qu%C3%A9%20sirve%20y%20mu%C3%A9strame%20un%20ejemplo%20m%C3%ADnimo%20comentado%20l%C3%ADnea%20a%20l%C3%ADnea. "Explícamelo con la IA de Google (AI Mode)")<!--[[cpp|C++]]--> | es el lenguaje de uikit; el más completo | los [tutoriales](../tutoriales/01-hola-mundo.md) |
| [Python](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABPython%C2%BB%20en%20Python%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[python|Python]]--> | un paquete sin nada que compilar (`pulsar_uikit`) | [uikit con Python](../otros-lenguajes/python.md) |
| [Rust](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20Rust%20desde%20cero.%20%C2%BFQu%C3%A9%20es%20%C2%ABRust%C2%BB%3F%20Expl%C3%ADcalo%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20un%20ejemplo%20corto%20comentado. "Explícamelo con la IA de Google (AI Mode)")<!--[[rust|Rust]]--> | dos paquetes ([crates](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20Rust%20desde%20cero.%20%C2%BFQu%C3%A9%20es%20%C2%ABcrate%C2%BB%3F%20Expl%C3%ADcalo%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20un%20ejemplo%20corto%20comentado. "Explícamelo con la IA de Google (AI Mode)")<!--[[crate|crates]]-->), uno seguro y otro "en bruto" | [uikit con Rust](../otros-lenguajes/rust.md) |

Python y Rust no tienen una copia de uikit: usan por debajo la misma librería, a través de la [API en C](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABAPI%20de%20C%C2%BB%20en%20programaci%C3%B3n%20con%20C%2B%2B%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[c-api|API en C]]-->. Más detalle en la [referencia de los bindings](../../bindings/README.md) (en inglés).

## Cómo encajan las piezas

Un programa con uikit siempre tiene la misma forma. De fuera hacia dentro:

```
 App                      <- el "director de orquesta": una sola por programa
  └─ Window (ventana)     <- cada recuadro con título y botones de cerrar
      └─ VStack           <- una pila vertical: "pon estas cosas una debajo de otra"
          ├─ Label        <- un texto
          ├─ Slider       <- un deslizador
          └─ Button       <- un botón
```

* La [App](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABaplicaci%C3%B3n%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[app|App]]--> arranca el programa y mantiene vivo el **bucle de eventos**.
* Una [ventana](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABventana%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[window|ventana]]--> es un recuadro en pantalla. Un programa puede tener varias.
* Todo lo que hay dentro de una ventana es un [widget](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABwidget%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[widget|widget]]--> ("pieza de interfaz"). Se organizan en un árbol: cada pieza puede contener otras. Lo explicamos en [El árbol de widgets](../conceptos/01-arbol-de-widgets.md).
* Para decidir dónde va cada cosa se usan pilas ([VStack](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABVStack%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[vstack|VStack]]--> vertical, [HStack](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABHStack%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[hstack|HStack]]--> horizontal): eso es el [maquetado](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABdisposici%C3%B3n%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[layout|maquetado]]-->.

El [bucle de eventos](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABbucle%20de%20eventos%C2%BB%20en%20inform%C3%A1tica%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[event-loop|bucle de eventos]]--> es un camarero que nunca se sienta: espera, y cuando alguien hace algo (un clic, una tecla, cambiar el tamaño de la ventana) lo atiende, avisa a quien corresponda y vuelve a esperar. Cada cosa que ocurre se llama [evento](https://www.google.com/search?udm=50&q=Soy%20nuevo%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABevento%C2%BB%3F%20Expl%C3%ADcalo%20con%20palabras%20sencillas%2C%20una%20analog%C3%ADa%20y%20un%20ejemplo%20corto. "Explícamelo con la IA de Google (AI Mode)")<!--[[event|evento]]-->. Para que tu programa reaccione le entregas a un botón un [callback](https://www.google.com/search?udm=50&q=Soy%20nuevo%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABcallback%C2%BB%3F%20Expl%C3%ADcalo%20con%20palabras%20sencillas%2C%20una%20analog%C3%ADa%20y%20un%20ejemplo%20corto. "Explícamelo con la IA de Google (AI Mode)")<!--[[callback|callback]]-->: "cuando te pulsen, llama a esto".

```
 el usuario hace clic ──► evento ──► el botón lo recibe ──► llama a tu callback
                                                              └─ cambias el texto de una etiqueta
                                                                   └─ la ventana se redibuja
```

## Qué necesitas saber antes

Casi nada. Esta es la lista completa y se aprende en cinco minutos:

* Un **programa** es un archivo de texto con instrucciones que un [compilador](https://www.google.com/search?udm=50&q=Soy%20principiante%20y%20uso%20Linux%20%28Arch%20o%20Debian%29.%20Expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABcompilador%C2%BB%2C%20para%20qu%C3%A9%20sirve%20al%20programar%20y%20c%C3%B3mo%20se%20usa%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[compiler|compilador]]--> convierte en algo que el ordenador puede ejecutar.
* Una [variable](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABvariable%C2%BB%20en%20C%2B%2B%3F%20Expl%C3%ADcalo%20paso%20a%20paso%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20un%20ejemplo%20corto%20de%20c%C3%B3digo. "Explícamelo con la IA de Google (AI Mode)")<!--[[variable|variable]]--> es una caja con nombre donde guardas un dato (`int vidas = 3;`).
* Una [función](https://www.google.com/search?udm=50&q=Quiero%20aprender%20C%2B%2B%20desde%20cero%3A%20expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABfunci%C3%B3n%C2%BB%2C%20para%20qu%C3%A9%20sirve%20y%20mu%C3%A9strame%20un%20ejemplo%20m%C3%ADnimo%20comentado%20l%C3%ADnea%20a%20l%C3%ADnea. "Explícamelo con la IA de Google (AI Mode)")<!--[[function|función]]--> es un trozo de código con nombre que puedes llamar las veces que quieras.
* Hace falta saber abrir una [terminal](https://www.google.com/search?udm=50&q=Soy%20principiante%20y%20uso%20Linux%20%28Arch%20o%20Debian%29.%20Expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABterminal%C2%BB%2C%20para%20qu%C3%A9%20sirve%20al%20programar%20y%20c%C3%B3mo%20se%20usa%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[terminal|terminal]]--> y escribir un comando. Te lo explicamos en [Instalar uikit](instalar.md).

Cada palabra técnica de estas páginas es un enlace: pulsándolo se abre **Google AI Mode** con una pregunta ya escrita para que te lo explique como a un principiante. Todas están además en el [glosario](../glosario.md) con una definición corta que no necesita internet.

Si usas una IA para programar, estas páginas son buenas aliadas: te dan el vocabulario para entender lo que te devuelve y para pedirle mejor lo que quieres.

## Siguiente paso

[Instalar uikit](instalar.md) y, justo después, [tu primera app](primera-app.md).
