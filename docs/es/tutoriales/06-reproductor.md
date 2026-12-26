# Tutorial 6: Un reproductor de vídeo y audio

**Qué conseguirás:** una ventana que abre un vídeo o una canción, con botón de pausa, barra para saltar a otro momento
y reloj. Es el primer tutorial en el que **dibujamos nosotros mismos** una parte de la ventana.

![El reproductor mostrando un vídeo de prueba de colores, con el botón Pause, la barra y el tiempo 0:00 / 0:05](../../images/tutorials/06-player-playing.png)

## 1. Objetivo

Un reproductor pequeñito y completo: abrir archivo (botón o arrastrando), play/pausa, barra de posición y tiempo.
Sin archivo, la ventana muestra un mensaje amable en lugar de una pantalla vacía.

## 2. Conceptos nuevos

* Un [reproductor multimedia (MediaPlayer)](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABreproductor%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[media-player|reproductor multimedia (MediaPlayer)]]--> es la pieza que lee un archivo de vídeo o audio, lo decodifica y te va dando
  las imágenes y el sonido en el momento justo. uikit usa [FFmpeg](https://www.google.com/search?udm=50&q=Soy%20principiante%20y%20uso%20Linux%20%28Arch%20o%20Debian%29.%20Expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABFFmpeg%C2%BB%2C%20para%20qu%C3%A9%20sirve%20al%20programar%20y%20c%C3%B3mo%20se%20usa%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[ffmpeg|FFmpeg]]-->, una biblioteca muy conocida para esto.
* Una [biblioteca compartida](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABlibrer%C3%ADa%20compartida%C2%BB%20en%20Linux%20cuando%20desarrollo%20programas%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20los%20comandos%20m%C3%A1s%20b%C3%A1sicos%20de%20ejemplo. "Explícamelo con la IA de Google (AI Mode)")<!--[[shared-library|biblioteca compartida]]--> es código ya compilado que varios programas usan a la vez. `MediaPlayer` vive en
  una aparte, `uikit::media`, así que hay que decírselo a [CMake](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABcmake%C2%BB%20en%20Linux%20cuando%20desarrollo%20programas%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20los%20comandos%20m%C3%A1s%20b%C3%A1sicos%20de%20ejemplo. "Explícamelo con la IA de Google (AI Mode)")<!--[[cmake|CMake]]--> (verás cómo).
* Un [widget propio](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABwidget%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[widget|widget propio]]-->: hasta ahora usamos piezas hechas (`Label`, `Button`). Aquí creamos `VideoView`, una **clase**
  ([clase](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABclase%C2%BB%20en%20programaci%C3%B3n%20con%20C%2B%2B%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[class|clase]]-->) nueva que hereda de `Widget`. *Heredar* es partir de una pieza que ya existe y añadirle cosas.
* [Painter](https://www.google.com/search?udm=50&q=Estoy%20aprendiendo%20a%20crear%20aplicaciones%20de%20escritorio%20con%20uikit%2C%20una%20librer%C3%ADa%20de%20interfaces%20gr%C3%A1ficas%20en%20C%2B%2B.%20Expl%C3%ADcame%20como%20a%20un%20principiante%20qu%C3%A9%20es%20%C2%ABPainter%C2%BB%20en%20una%20interfaz%20gr%C3%A1fica%2C%20con%20una%20analog%C3%ADa%20y%20un%20ejemplo%20muy%20sencillo%20en%20C%2B%2B. "Explícamelo con la IA de Google (AI Mode)")<!--[[painter|Painter]]-->: el "pincel" que recibe `draw()`. Con él dibujas rectángulos, texto, imágenes, vídeo...
* [Fotograma (frame)](https://www.google.com/search?udm=50&q=Soy%20nuevo%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABfotograma%C2%BB%3F%20Expl%C3%ADcalo%20con%20palabras%20sencillas%2C%20una%20analog%C3%ADa%20y%20un%20ejemplo%20corto. "Explícamelo con la IA de Google (AI Mode)")<!--[[frame|Fotograma (frame)]]-->: cada una de las imágenes que se dibujan en pantalla. Un vídeo a 25 fotogramas por segundo
  cambia de imagen 25 veces cada segundo; `requestAnimationFrame()` significa "dibújame otra vez enseguida".
* [La tarjeta gráfica (GPU)](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABGPU%C2%BB%20en%20el%20escritorio%20de%20Linux%20y%20en%20las%20aplicaciones%20gr%C3%A1ficas%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20sin%20jerga. "Explícamelo con la IA de Google (AI Mode)")<!--[[gpu|La tarjeta gráfica (GPU)]]-->: el chip que dibuja rápido. `VideoTexture` es una imagen que vive allí.
* Un [hilo](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABhilo%C2%BB%20en%20inform%C3%A1tica%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[thread|hilo]]-->: una línea de ejecución. Leer y decodificar el vídeo ocurre en hilos propios para no congelar la ventana.
  Lo que tocas tú (widgets) siempre va en el [hilo de la interfaz](https://www.google.com/search?udm=50&q=Soy%20principiante%20en%20interfaces%20gr%C3%A1ficas%20con%20C%2B%2B.%20%C2%BFQu%C3%A9%20es%20%C2%ABhilo%20de%20la%20interfaz%C2%BB%20%28en%20el%20contexto%20de%20una%20librer%C3%ADa%20de%20widgets%20como%20uikit%29%20y%20para%20qu%C3%A9%20se%20usa%3F%20Dame%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20m%C3%ADnimo. "Explícamelo con la IA de Google (AI Mode)")<!--[[ui-thread|hilo de la interfaz]]-->.
* [Arrastrar y soltar](https://www.google.com/search?udm=50&q=Soy%20nuevo%20en%20programaci%C3%B3n.%20%C2%BFQu%C3%A9%20significa%20%C2%ABarrastrar%20y%20soltar%C2%BB%3F%20Expl%C3%ADcalo%20con%20palabras%20sencillas%2C%20una%20analog%C3%ADa%20y%20un%20ejemplo%20corto. "Explícamelo con la IA de Google (AI Mode)")<!--[[drag-and-drop|Arrastrar y soltar]]-->: `window.onFilesDropped(...)` te avisa cuando alguien suelta archivos sobre la ventana.
* `app.after(segundos, función)` ejecuta algo **más tarde** en el hilo de la interfaz. Lo usamos como un reloj que se repite.

## 3. El código completo

El archivo está en [`docs/tutorials/code/06-player.cpp`](../../tutorials/code/06-player.cpp).

<!-- example: docs/tutorials/code/06-player.cpp -->
```cpp
#include <uikit/media_player.hpp>  // MediaPlayer vive en su propia biblioteca (uikit::media)
#include <uikit/uikit.hpp>
using namespace uikit;

// Un widget propio: la "pantalla" donde se dibuja el vídeo. Hereda de Widget.
class VideoView : public Widget {
public:
    // Abre un archivo. Devuelve true si todo fue bien; si no, guarda el motivo en message.
    bool load(const std::string& path) {
        std::string error;
        if (!m_player.open(path, error)) {
            m_message = error;
            return false;
        }
        m_message.clear();
        m_player.play();
        return true;
    }
    MediaPlayer& player() { return m_player; }  // para que main() pueda dar a play, pause, seek...

    [[nodiscard]] bool expandsContent(Axis) const override { return true; }  // ocupa todo el espacio libre

    // draw() se llama cada vez que hay que pintar la ventana.
    void draw(Painter& p) override {
        const Rect r = frame();
        p.fillRect(r, Color::black());
        if (!m_player.isOpen()) {  // sin archivo: un mensaje amable
            p.drawText(m_message.empty() ? "Drop a video or audio file here" : m_message, r,
                       theme().font(TextStyle::Body), Color::white(), TextAlign::Center);
            return;
        }
        MediaPlayer::Frame frame;
        if (m_player.takeFrame(frame)) {  // ¿hay un fotograma nuevo que toque enseñar ahora?
            if (!m_texture) m_texture = VideoTexture::create();
            if (frame.uploadTo(*m_texture)) m_shown = std::move(frame);  // lo subimos a la tarjeta gráfica
            else m_player.disableZeroCopy();
        }
        if (m_texture && !m_texture->isEmpty()) {
            float w = r.width, h = w / static_cast<float>(m_player.aspect());  // respetamos la proporción del vídeo
            if (h > r.height) { h = r.height; w = h * static_cast<float>(m_player.aspect()); }
            p.drawVideo({r.center().x - w / 2, r.center().y - h / 2, w, h}, *m_texture);
        }
        if (m_player.isPlaying() || m_player.isSeeking()) requestAnimationFrame();  // "pídeme otro dibujo enseguida"
    }

private:
    MediaPlayer m_player;
    std::shared_ptr<VideoTexture> m_texture;
    MediaPlayer::Frame m_shown;
    std::string m_message;
};

// Convierte segundos en "m:ss".
static std::string formatTime(double seconds) {
    int s = static_cast<int>(seconds);
    return std::to_string(s / 60) + ":" + (s % 60 < 10 ? "0" : "") + std::to_string(s % 60);
}

int main(int argc, char** argv) {
    App app("tutorial-player", "es.example.TutorialPlayer");
    app.setDefaultAppearanceMode(AppearanceMode::Dark);
    auto& window = app.createWindow({.title = "Player", .width = 640, .height = 440});

    auto video = Custom<VideoView>();  // nuestro widget dentro de un "manejador"
    auto playButton = Button("Play").style(ButtonStyle::Prominent).disabled();
    auto openButton = Button("Open...");
    auto seekBar = Slider(0.0f, 0.0f, 1.0f).disabled();
    auto timeLabel = Label("0:00 / 0:00").verbatim();

    // Abre un archivo y activa los controles si funcionó.
    auto openFile = [=](const std::string& path) mutable {
        bool ok = video.node()->load(path);
        playButton.setDisabled(!ok);
        seekBar.setDisabled(!ok);
        if (ok) playButton.setTitle("Pause");
    };

    playButton.onClick([=]() mutable {
        MediaPlayer& player = video.node()->player();
        if (player.isPlaying()) {
            player.pause();
            playButton.setTitle("Play");
        } else {
            if (player.ended()) player.seek(0);  // si terminó, empezamos de nuevo
            player.play();
            playButton.setTitle("Pause");
        }
    });

    // Al mover el deslizador saltamos a esa parte del archivo (el valor va de 0 a 1).
    seekBar.onChange([=](float fraction) {
        MediaPlayer& player = video.node()->player();
        player.seek(fraction * player.duration());
    });

    // El botón "Open..." muestra el selector de archivos del sistema. Su respuesta llega cuando el usuario elige.
    openButton.onClick([&app, &window, openFile]() mutable {
        app.openFiles({{"Video and audio", "mp4;mkv;webm;mov;avi;mp3;wav;flac;ogg"}, {"All files", "*"}}, false,
                      [openFile](std::vector<std::string> paths) mutable {
                          if (!paths.empty()) openFile(paths.front());
                      },
                      &window);
    });

    // Arrastrar un archivo sobre la ventana también lo abre.
    window.onFilesDropped([openFile](const std::vector<std::string>& paths) mutable {
        if (!paths.empty()) openFile(paths.front());
    });

    window.setContent(VStack({video,
                              HStack({openButton, playButton, seekBar, timeLabel}).spacing(10).padding(12)})
                          .spacing(0));

    // Cada 0.2 segundos actualizamos el deslizador y el reloj. after() ejecuta algo más tarde en el hilo de la interfaz.
    std::function<void()> tick = [&] {
        MediaPlayer& player = video.node()->player();
        if (player.isOpen() && player.duration() > 0) {
            seekBar.setValue(static_cast<float>(player.position() / player.duration()));
            timeLabel.node()->setText(formatTime(player.position()) + " / " + formatTime(player.duration()));
            if (player.ended()) playButton.setTitle("Play");
        }
        app.after(0.2, tick);
    };
    tick();

    if (argc > 1) openFile(argv[1]);  // opcional: ./player video.mp4
    return app.run();
}
```

## 4. Qué hace, paso a paso

1. **La clase `VideoView`.** Es la pantalla del reproductor. Guarda un `MediaPlayer`, una textura (la imagen en la GPU) y un
   mensaje. `load()` abre un archivo y empieza a reproducir; si falla, guarda el motivo para enseñarlo.
2. **`draw()`: pintar.** uikit la llama cada vez que hay que dibujar. Primero rellena de negro. Si no hay archivo, escribe
   el mensaje en el centro y termina. Si hay, pregunta al reproductor "¿hay una imagen nueva que toque enseñar ya?"
   (`takeFrame`), la sube a la GPU (`uploadTo`) y la dibuja respetando las proporciones del vídeo (`drawVideo`).
3. **Seguir pidiendo dibujos.** Mientras suena o salta (`isPlaying`/`isSeeking`), `requestAnimationFrame()` pide otro dibujo.
   Si estás en pausa no pide nada: la app **no gasta batería** mientras no pasa nada.
4. **Los controles.** En `main` creamos botones, una barra (`Slider` de 0 a 1) y un reloj. Empiezan **desactivados**
   (`.disabled()`) porque aún no hay archivo.
5. **`openFile`.** Una lambda que abre el archivo y activa los controles. Se usa desde tres sitios: el botón "Open...",
   arrastrar un archivo y el argumento de la línea de comandos (`./player video.mp4`).
6. **Play/Pausa.** Si suena: pausa y el botón dice "Play". Si no: si ya terminó vuelve al principio (`seek(0)`) y reproduce.
7. **Saltar.** Al mover la barra, `seek(fracción × duración)` salta a ese punto.
8. **El reloj.** `tick` se llama a sí misma cada 0,2 s con `app.after(0.2, tick)`: actualiza la barra y el texto "m:ss / m:ss".
9. **Abrir archivos.** `app.openFiles(...)` abre el selector de archivos del sistema. No espera: cuando el usuario elige, uikit llama
   a tu lambda con la lista de rutas. Una lista vacía significa "canceló".

## 5. Compilar y ejecutar

Este programa usa una biblioteca más. En el `CMakeLists.txt` hay que **enlazar** `uikit::media` además de `uikit::uikit`:

```cmake
cmake_minimum_required(VERSION 3.21)
project(mi-reproductor CXX)

find_package(uikit REQUIRED)
add_executable(mi-reproductor main.cpp)
target_link_libraries(mi-reproductor PRIVATE uikit::uikit uikit::media)
```

```sh
cmake -S . -B build -G Ninja
cmake --build build
./build/mi-reproductor                 # abre la ventana vacía; arrastra un archivo encima
./build/mi-reproductor mi-video.mp4    # o pásale un archivo directamente
```

(Probamos exactamente esta receta: compila y arranca.) ¿No tienes un vídeo? Con `ffmpeg` puedes fabricar uno de cinco
segundos:

```sh
ffmpeg -f lavfi -i testsrc=size=480x270:rate=25:duration=5 -f lavfi -i sine=frequency=440:duration=5 \
       -c:v libx264 -pix_fmt yuv420p -c:a aac -shortest prueba.mp4
```

## 6. Qué verás

Sin argumentos: una ventana negra con "Drop a video or audio file here" y los controles apagados.

![El reproductor sin archivo](../../images/tutorials/06-player.png)

Con un archivo: el vídeo ocupa la ventana, el botón pasa a "Pause", la barra avanza y el reloj cuenta. La captura de arriba se hizo con el
vídeo de prueba (esa "carta de ajuste" de colores) generado con el comando de más arriba.

## 7. Prueba a cambiar...

1. **Más formatos.** En el filtro de `openFiles` añade `;m4a;opus` a la lista de extensiones.
2. **Volumen inicial.** En `load()`, antes de `m_message.clear();`, escribe `m_player.setVolume(0.3f);` (de 0 a 1).
3. **Botón "-10 s".** Crea `auto back = Button("-10 s").onClick([=]() mutable { MediaPlayer& p = video.node()->player(); p.seek(p.position() > 10 ? p.position() - 10 : 0); });`
   y ponlo en la `HStack` junto a `playButton`.
4. **Modo del sistema.** Borra la línea `app.setDefaultAppearanceMode(AppearanceMode::Dark);`: ahora sigue el claro/oscuro del sistema.
5. **Reloj más fino.** Cambia `0.2` por `0.05` en `app.after`. ¿Se nota?

(Compilamos las cuatro primeras para asegurarnos de que son válidas.)

## 8. Si algo falla

* **El enlazador dice `undefined reference to 'uikit::MediaPlayer::...'`** (en español: "referencia sin definir"): te falta
  `uikit::media` en `target_link_libraries`. Lo reprodujimos quitándolo. El *compilador* encontró todo, pero el
  [enlazador](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABerror%20de%20enlazado%C2%BB%20en%20Linux%20cuando%20desarrollo%20programas%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20los%20comandos%20m%C3%A1s%20b%C3%A1sicos%20de%20ejemplo. "Explícamelo con la IA de Google (AI Mode)")<!--[[linker-error|enlazador]]--> (el paso que une las piezas) no encuentra el código de `MediaPlayer`.
* **`'MediaPlayer' no nombra a un tipo`** (`'MediaPlayer' does not name a type`): falta `#include <uikit/media_player.hpp>`.
* **"Could not open..." o el mensaje de error del archivo en la pantalla:** la ruta está mal o el formato no se reconoce. El texto sale
  de `m_player.open(path, error)`.
* **Se ve la imagen pero no suena:** mira que tu sistema tenga un dispositivo de audio. En pruebas automáticas usamos
  `SDL_AUDIODRIVER=dummy` (sonido "falso") precisamente para no hacer ruido.
* **La barra se mueve a tirones al arrastrar:** el reloj (`tick`) también la mueve; es normal en esta versión simple.

## 9. Lo que has aprendido

* Puedes crear tu propio widget heredando de `Widget` y dibujando en `draw()`.
* `MediaPlayer` reproduce; tú solo le pides imágenes y se las pintas.
* Una biblioteca extra se enlaza en CMake con `target_link_libraries`.
* `app.after()` es un reloj sencillo y `requestAnimationFrame()` solo se pide cuando hace falta.

← [Tutorial 5](05-ajustes.md) · [Índice](../README.md) · [Tutorial 7: varias ventanas](07-varias-ventanas.md) →
