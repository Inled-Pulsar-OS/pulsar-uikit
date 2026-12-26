# Galería: mira cómo se ve cada cosa

**Lo que te llevas de esta página:** una vista rápida de todas las piezas de uikit con su aspecto real, para que sepas qué existe antes de programarlo.

[Índice](README.md)

Las capturas salen de la propia galería de uikit (`uikit-gallery`), una aplicación hecha con uikit que enseña cada pieza viva, con su código. En modo oscuro del navegador verás la versión oscura. Cada apartado enlaza con la referencia técnica de la pieza (en inglés).

## Cómo ejecutar la galería

La galería **no** viene en el paquete `pulsar-uikit`: hay que compilarla con `-DUIKIT_BUILD_APPS=ON` (explicado en [Instalar uikit](empieza/instalar.md#3-configura-y-compila)). Después, desde la carpeta del repositorio:

```sh
./build/applications/component_gallery/uikit-gallery
```

Se abre una ventana con todas las páginas, un buscador y botones para cambiar entre claro y oscuro, el color de acento y el jelly. Para ver una página concreta: `uikit-gallery --page button`. La lista de páginas: `uikit-gallery --list-pages`.

**Sin abrir ventanas en tu escritorio** (para guardar una captura de una página), dentro de una sesión aislada con pantalla virtual:

```sh
tests/isolated-session.sh ./build/applications/component_gallery/uikit-gallery --page toggle --screenshot toggle.png
```

Opciones útiles: `--appearance dark`, `--accent purple`, `--lang es`, `--size 900x600`, `--bare` (solo la página, sin el marco de la galería). Así se generan las imágenes de esta página (`tools/gallery-screenshots.sh`).

![La galería de uikit](../images/components/gallery-light.png)

## Controles

### Botón

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/button-dark.png"><img alt="Botón" src="../images/components/button.png" width="420"></picture>

Lo que se pulsa para hacer algo. Tiene varios estilos: normal, destacado, sin borde, destructivo y de cristal.

Referencia técnica: [button](../components/button.md)

### Deslizador

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/slider-dark.png"><img alt="Deslizador" src="../images/components/slider.png" width="420"></picture>

Para elegir un número arrastrando una pieza a lo largo de una barra, como el volumen.

Referencia técnica: [slider](../components/slider.md)

### Barra de progreso

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/progress_bar-dark.png"><img alt="Barra de progreso" src="../images/components/progress_bar.png" width="420"></picture>

Una [barra de progreso](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABProgressBar%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[progress-bar|barra de progreso]]--> muestra cuánto falta para acabar algo, o gira sin fin cuando no se sabe cuánto falta.

Referencia técnica: [progress_bar](../components/progress_bar.md)

## Texto y entrada

### Etiqueta

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/label-dark.png"><img alt="Etiqueta" src="../images/components/label.png" width="420"></picture>

Texto que se muestra y no se edita: títulos, explicaciones, resultados. Tiene una escala de tamaños.

Referencia técnica: [label](../components/label.md)

### Campo de texto

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/text_field-dark.png"><img alt="Campo de texto" src="../images/components/text_field.png" width="420"></picture>

Una casilla donde el usuario escribe: un nombre, una búsqueda, una contraseña.

Referencia técnica: [text_field](../components/text_field.md)

## Elegir

### Interruptor

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/toggle-dark.png"><img alt="Interruptor" src="../images/components/toggle.png" width="420"></picture>

Un interruptor de encendido y apagado, con una perilla elástica.

Referencia técnica: [toggle](../components/toggle.md)

### Casilla

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/checkbox-dark.png"><img alt="Casilla" src="../images/components/checkbox.png" width="420"></picture>

Marcar o desmarcar una opción, por ejemplo "Acepto las condiciones".

Referencia técnica: [checkbox](../components/checkbox.md)

### Control segmentado

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/segmented_control-dark.png"><img alt="Control segmentado" src="../images/components/segmented_control.png" width="420"></picture>

Varias opciones pegadas de las que se elige una: Día / Semana / Mes.

Referencia técnica: [segmented_control](../components/segmented_control.md)

### Selector desplegable

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/picker-dark.png"><img alt="Selector desplegable" src="../images/components/picker.png" width="420"></picture>

Una lista desplegable para cuando hay más opciones de las que caben en un control segmentado.

## Navegación

### Barra lateral

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/sidebar-dark.png"><img alt="Barra lateral" src="../images/components/sidebar.png" width="420"></picture>

La lista de secciones a la izquierda de muchas apps; el cristal pasa por debajo de los botones de la ventana.

Referencia técnica: [sidebar](../components/sidebar.md)

### Vista dividida

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/split_view-dark.png"><img alt="Vista dividida" src="../images/components/split_view.png" width="420"></picture>

Divide la ventana en zonas (por ejemplo barra lateral y contenido) con un separador que se arrastra.

Referencia técnica: [split_view](../components/split_view.md)

### Barra de herramientas

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/toolbar-dark.png"><img alt="Barra de herramientas" src="../images/components/toolbar.png" width="420"></picture>

Los botones de arriba de la ventana, integrados en la barra de título.

Referencia técnica: [toolbar](../components/toolbar.md)

### Atrás y adelante

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/nav_pill-dark.png"><img alt="Atrás y adelante" src="../images/components/nav_pill.png" width="420"></picture>

La píldora con las flechas de historial, igual en todas las apps.

Referencia técnica: [toolbar](../components/toolbar.md)

## Contenedores y maquetación

### Pilas y espaciadores

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/stacks-dark.png"><img alt="Pilas y espaciadores" src="../images/components/stacks.png" width="420"></picture>

Colocar cosas en fila o en columna, y empujar con espacios flexibles.

Referencia técnica: [layout](../layout.md)

### Modificadores

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/modifiers-dark.png"><img alt="Modificadores" src="../images/components/modifiers.png" width="420"></picture>

La cadena de ajustes que acepta cualquier pieza: margen, tamaño, fondo, esquinas, tooltip...

Referencia técnica: [layout](../layout.md)

### Maquetación propia

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/flow_layout-dark.png"><img alt="Maquetación propia" src="../images/components/flow_layout.png" width="420"></picture>

Cuando las pilas no bastan, escribes tu propio contenedor; este reparte etiquetas en filas.

Referencia técnica: [drawing](../drawing.md)

### Vista con desplazamiento

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/scroll_view-dark.png"><img alt="Vista con desplazamiento" src="../images/components/scroll_view.png" width="420"></picture>

Muestra contenido más largo que la ventana y deja desplazarlo, con inercia y rebote.

Referencia técnica: [scroll_view](../components/scroll_view.md)

### Formulario

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/form-dark.png"><img alt="Formulario" src="../images/components/form.png" width="420"></picture>

Secciones de filas con título y un control a la derecha, como los Ajustes del sistema.

Referencia técnica: [form](../components/form.md)

### Imagen

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/image-dark.png"><img alt="Imagen" src="../images/components/image.png" width="420"></picture>

Muestra una imagen de un archivo o de memoria.

Referencia técnica: [image](../components/image.md)

## Menús y ventanitas

### Menú

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/menu-dark.png"><img alt="Menú" src="../images/components/menu.png" width="420"></picture>

Una lista de acciones que aparece al pulsar un botón.

Referencia técnica: [menu](../components/menu.md)

### Menú contextual

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/context_menu-dark.png"><img alt="Menú contextual" src="../images/components/context_menu.png" width="420"></picture>

El menú que sale al pulsar con el botón derecho sobre algo.

Referencia técnica: [menu](../components/menu.md)

### Popover

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/popover-dark.png"><img alt="Popover" src="../images/components/popover.png" width="420"></picture>

Un [popover](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABPopover%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[popover|popover]]--> es una ventanita flotante con contenido, anclada a un botón.

Referencia técnica: [popover](../components/popover.md)

### Tooltip

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/tooltip-dark.png"><img alt="Tooltip" src="../images/components/tooltip.png" width="420"></picture>

El texto de ayuda que aparece al dejar el puntero quieto sobre un control.

Referencia técnica: [layout](../layout.md)

## Ventanas y diálogos

### Ventanas

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/windows-dark.png"><img alt="Ventanas" src="../images/components/windows.png" width="420"></picture>

Crear y gestionar ventanas: título, tamaño, cierre, varias a la vez.

Referencia técnica: [windows](../windows.md)

### Ventana de diálogo

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/dialog_window-dark.png"><img alt="Ventana de diálogo" src="../images/components/dialog_window.png" width="420"></picture>

Una ventana sin barra de título para avisos y preguntas rápidas.

Referencia técnica: [windows](../windows.md)

### Selectores de archivos

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/file_pickers-dark.png"><img alt="Selectores de archivos" src="../images/components/file_pickers.png" width="420"></picture>

Dejar que el usuario elija archivos o una carpeta con el diálogo del sistema.

Referencia técnica: [windows](../windows.md)

## Iconos

### Iconos

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/icons-dark.png"><img alt="Iconos" src="../images/components/icons.png" width="420"></picture>

Cientos de iconos incluidos, que cambian de color con el tema.

Referencia técnica: [icons](../icons.md)

### Iconos de aplicaciones

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/app_icons-dark.png"><img alt="Iconos de aplicaciones" src="../images/components/app_icons.png" width="420"></picture>

El icono real de una app instalada, tal como lo muestra el escritorio.

Referencia técnica: [icons](../icons.md)

## Color y tema

### Colores del tema

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/theme_colors-dark.png"><img alt="Colores del tema" src="../images/components/theme_colors.png" width="420"></picture>

La paleta de colores con nombre que cambia sola entre claro y oscuro.

Referencia técnica: [theming](../theming.md)

### Ajustes de apariencia

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/appearance_settings-dark.png"><img alt="Ajustes de apariencia" src="../images/components/appearance_settings.png" width="420"></picture>

Un bloque listo para que el usuario elija automático, claro u oscuro y un color de acento.

Referencia técnica: [appearance_settings](../components/appearance_settings.md)

### Escala tipográfica

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/type_scale-dark.png"><img alt="Escala tipográfica" src="../images/components/type_scale.png" width="420"></picture>

Los tamaños de letra predefinidos, del título gigante al pie de foto.

Referencia técnica: [theming](../theming.md)

### Fuentes

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/fonts-dark.png"><img alt="Fuentes" src="../images/components/fonts.png" width="420"></picture>

Usar otras fuentes del sistema o tus propios archivos de tipografía.

Referencia técnica: [theming](../theming.md)

## Animación y jelly

### Animación

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/animation-dark.png"><img alt="Animación" src="../images/components/animation.png" width="420"></picture>

Mover y transformar cosas suavemente de un valor a otro.

Referencia técnica: [animation](../animation.md)

### Jelly

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/jelly-dark.png"><img alt="Jelly" src="../images/components/jelly.png" width="420"></picture>

El efecto de gelatina: los controles se aplastan y rebotan. Diseñado por Angelo Mario Pavia.

Referencia técnica: [jelly](../jelly.md)

## Liquid Glass

### Materiales

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/materials-dark.png"><img alt="Materiales" src="../images/components/materials.png" width="420"></picture>

El cristal desenfocado y teñido que separa lo que flota del contenido de debajo.

Referencia técnica: [liquid-glass](../liquid-glass.md)

### Liquid Glass

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/liquid_glass-dark.png"><img alt="Liquid Glass" src="../images/components/liquid_glass.png" width="420"></picture>

Lente, borde de luz y un toque de dispersión; se puede activar o desactivar.

Referencia técnica: [liquid-glass](../liquid-glass.md)

## Dibujo propio

### Lienzo

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/canvas-dark.png"><img alt="Lienzo" src="../images/components/canvas.png" width="420"></picture>

Una zona donde dibujas lo que quieras con líneas, formas y colores.

Referencia técnica: [drawing](../drawing.md)

### Pieza propia

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/custom_widget-dark.png"><img alt="Pieza propia" src="../images/components/custom_widget.png" width="420"></picture>

Crear un control nuevo y reutilizable que se mide, se dibuja y reacciona.

Referencia técnica: [drawing](../drawing.md)

## Medios

### Reproductor

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/media_player-dark.png"><img alt="Reproductor" src="../images/components/media_player.png" width="420"></picture>

Reproducir vídeo y audio de un archivo.

Referencia técnica: [media](../media.md)

### Salida de audio

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/audio_output-dark.png"><img alt="Salida de audio" src="../images/components/audio_output.png" width="420"></picture>

Enviar sonido generado por ti a los altavoces.

Referencia técnica: [media](../media.md)

## Entrada y eventos

### Atajos de teclado

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/shortcuts-dark.png"><img alt="Atajos de teclado" src="../images/components/shortcuts.png" width="420"></picture>

Reaccionar a combinaciones como Ctrl+N.

Referencia técnica: [events](../events.md)

### Cursores

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/cursors-dark.png"><img alt="Cursores" src="../images/components/cursors.png" width="420"></picture>

Cambiar la forma del puntero sobre una zona: mano, texto, flechas de tamaño...

Referencia técnica: [events](../events.md)

### Arrastrar y soltar

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/drag_drop-dark.png"><img alt="Arrastrar y soltar" src="../images/components/drag_drop.png" width="420"></picture>

Soltar archivos sobre tu ventana, o arrastrarlos fuera.

Referencia técnica: [events](../events.md)

### Eventos del puntero

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/pointer_events-dark.png"><img alt="Eventos del puntero" src="../images/components/pointer_events.png" width="420"></picture>

Ver exactamente qué recibe una pieza: posición, botones, clics, rueda.

Referencia técnica: [events](../events.md)

## Servicios

### Ajustes guardados

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/settings-dark.png"><img alt="Ajustes guardados" src="../images/components/settings.png" width="420"></picture>

Recordar preferencias pequeñas entre ejecuciones.

Referencia técnica: [windows](../windows.md)

### Traducciones

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/i18n-dark.png"><img alt="Traducciones" src="../images/components/i18n.png" width="420"></picture>

Una app que se muestra en el idioma del usuario.

Referencia técnica: [translating](../translating.md)

### Lector de JSON

<picture><source media="(prefers-color-scheme: dark)" srcset="../images/components/json-dark.png"><img alt="Lector de JSON" src="../images/components/json.png" width="420"></picture>

Un lector sencillo de JSON para respuestas de herramientas y servicios.

Referencia técnica: [services](../services.md)

---

Siguiente: [los tutoriales](tutoriales/01-hola-mundo.md), donde usas estas piezas.
