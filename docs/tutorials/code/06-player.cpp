#include <uikit/media_player.hpp>   //es: MediaPlayer vive en su propia biblioteca (uikit::media)   //en: MediaPlayer lives in its own library (uikit::media)
#include <uikit/uikit.hpp>
using namespace uikit;

//es: Un widget propio: la "pantalla" donde se dibuja el vídeo. Hereda de Widget.
//en: A widget of our own: the "screen" where the video is drawn. It inherits from Widget.
class VideoView : public Widget {
public:
    //es: Abre un archivo. Devuelve true si todo fue bien; si no, guarda el motivo en message.
    //en: Opens a file. Returns true if all went well; otherwise it keeps the reason in message.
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
    MediaPlayer& player() { return m_player; }   //es: para que main() pueda dar a play, pause, seek...   //en: so main() can call play, pause, seek...

    [[nodiscard]] bool expandsContent(Axis) const override { return true; }   //es: ocupa todo el espacio libre   //en: takes all the free space

    //es: draw() se llama cada vez que hay que pintar la ventana.
    //en: draw() is called every time the window has to be painted.
    void draw(Painter& p) override {
        const Rect r = frame();
        p.fillRect(r, Color::black());
        if (!m_player.isOpen()) {   //es: sin archivo: un mensaje amable   //en: no file: a friendly message
            p.drawText(m_message.empty() ? "Drop a video or audio file here" : m_message, r,
                       theme().font(TextStyle::Body), Color::white(), TextAlign::Center);
            return;
        }
        MediaPlayer::Frame frame;
        if (m_player.takeFrame(frame)) {   //es: ¿hay un fotograma nuevo que toque enseñar ahora?   //en: is there a new picture due right now?
            if (!m_texture) m_texture = VideoTexture::create();
            if (frame.uploadTo(*m_texture)) m_shown = std::move(frame);   //es: lo subimos a la tarjeta gráfica   //en: we upload it to the graphics card
            else m_player.disableZeroCopy();
        }
        if (m_texture && !m_texture->isEmpty()) {
            float w = r.width, h = w / static_cast<float>(m_player.aspect());   //es: respetamos la proporción del vídeo   //en: we keep the video's proportions
            if (h > r.height) { h = r.height; w = h * static_cast<float>(m_player.aspect()); }
            p.drawVideo({r.center().x - w / 2, r.center().y - h / 2, w, h}, *m_texture);
        }
        if (m_player.isPlaying() || m_player.isSeeking()) requestAnimationFrame();   //es: "pídeme otro dibujo enseguida"   //en: "ask me to draw again very soon"
    }

private:
    MediaPlayer m_player;
    std::shared_ptr<VideoTexture> m_texture;
    MediaPlayer::Frame m_shown;
    std::string m_message;
};

//es: Convierte segundos en "m:ss".   //en: Turns seconds into "m:ss".
static std::string formatTime(double seconds) {
    int s = static_cast<int>(seconds);
    return std::to_string(s / 60) + ":" + (s % 60 < 10 ? "0" : "") + std::to_string(s % 60);
}

int main(int argc, char** argv) {
    App app("tutorial-player", "es.example.TutorialPlayer");
    app.setDefaultAppearanceMode(AppearanceMode::Dark);
    auto& window = app.createWindow({.title = "Player", .width = 640, .height = 440});

    auto video = Custom<VideoView>();   //es: nuestro widget dentro de un "manejador"   //en: our widget inside a "handle"
    auto playButton = Button("Play").style(ButtonStyle::Prominent).disabled();
    auto openButton = Button("Open...");
    auto seekBar = Slider(0.0f, 0.0f, 1.0f).disabled();
    auto timeLabel = Label("0:00 / 0:00").verbatim();

    //es: Abre un archivo y activa los controles si funcionó.
    //en: Opens a file and enables the controls if it worked.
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
            if (player.ended()) player.seek(0);   //es: si terminó, empezamos de nuevo   //en: if it ended, start over
            player.play();
            playButton.setTitle("Pause");
        }
    });

    //es: Al mover el deslizador saltamos a esa parte del archivo (el valor va de 0 a 1).
    //en: Moving the slider jumps to that part of the file (the value goes from 0 to 1).
    seekBar.onChange([=](float fraction) {
        MediaPlayer& player = video.node()->player();
        player.seek(fraction * player.duration());
    });

    //es: El botón "Open..." muestra el selector de archivos del sistema. Su respuesta llega cuando el usuario elige.
    //en: The "Open..." button shows the system file chooser. Its answer arrives when the user picks something.
    openButton.onClick([&app, &window, openFile]() mutable {
        app.openFiles({{"Video and audio", "mp4;mkv;webm;mov;avi;mp3;wav;flac;ogg"}, {"All files", "*"}}, false,
                      [openFile](std::vector<std::string> paths) mutable {
                          if (!paths.empty()) openFile(paths.front());
                      },
                      &window);
    });

    //es: Arrastrar un archivo sobre la ventana también lo abre.
    //en: Dragging a file onto the window opens it too.
    window.onFilesDropped([openFile](const std::vector<std::string>& paths) mutable {
        if (!paths.empty()) openFile(paths.front());
    });

    window.setContent(VStack({video,
                              HStack({openButton, playButton, seekBar, timeLabel}).spacing(10).padding(12)})
                          .spacing(0));

    //es: Cada 0.2 segundos actualizamos el deslizador y el reloj. after() ejecuta algo más tarde en el hilo de la interfaz.
    //en: Every 0.2 seconds we update the slider and the clock. after() runs something later on the UI thread.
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

    if (argc > 1) openFile(argv[1]);   //es: opcional: ./player video.mp4   //en: optional: ./player video.mp4
    return app.run();
}
