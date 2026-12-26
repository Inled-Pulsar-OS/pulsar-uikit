# Tutorial 6: A video and audio player

**What you will build:** a window that opens a video or a song, with a pause button, a bar to jump to another moment and a
clock. It is the first tutorial where **we draw part of the window ourselves**.

![The player showing a colourful test video, with the Pause button, the bar and the time 0:00 / 0:05](../../images/tutorials/06-player-playing.png)

## 1. Goal

A small but complete player: open a file (button or drag and drop), play/pause, position bar and time. With no file, the window
shows a friendly message instead of an empty screen.

## 2. New concepts

* A [media player (MediaPlayer)](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22media%20player%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[media-player|media player (MediaPlayer)]]--> is the piece that reads a video or audio file, decodes it and hands you the pictures and the
  sound at the right moment. uikit uses [FFmpeg](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20using%20Linux%20%28Arch%20or%20Debian%29.%20Explain%20what%20%22FFmpeg%22%20is%2C%20what%20it%20is%20for%20when%20programming%20and%20how%20it%20is%20used%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[ffmpeg|FFmpeg]]-->, a very well known library for this.
* A [shared library](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22shared%20library%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[shared-library|shared library]]--> is already compiled code that several programs use at once. `MediaPlayer` lives in a separate one,
  `uikit::media`, so we have to tell [CMake](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22CMake%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[cmake|CMake]]--> about it (you will see how).
* [A widget of our own](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22widget%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[widget|A widget of our own]]-->: so far we used ready-made pieces (`Label`, `Button`). Here we create `VideoView`, a new **class**
  ([class](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20complete%20beginner%20what%20%22class%22%20is%20in%20C%2B%2B%20programming%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[class|class]]-->) that inherits from `Widget`. *Inheriting* means starting from a piece that already exists and adding things to it.
* [Painter](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22Painter%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[painter|Painter]]-->: the "brush" that `draw()` receives. With it you draw rectangles, text, images, video...
* [Frame](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22frame%22%20mean%3F%20Explain%20it%20in%20plain%20words%2C%20with%20an%20analogy%20and%20a%20short%20example. "Explain it with Google's AI (AI Mode)")<!--[[frame|Frame]]-->: each of the pictures drawn on screen. A video at 25 frames per second changes its picture 25 times every
  second; `requestAnimationFrame()` means "draw me again very soon".
* [The graphics card (GPU)](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22GPU%22%20is%20on%20the%20Linux%20desktop%20and%20in%20graphical%20applications%2C%20with%20an%20everyday%20analogy%20and%20no%20jargon. "Explain it with Google's AI (AI Mode)")<!--[[gpu|The graphics card (GPU)]]-->: the chip that draws fast. `VideoTexture` is an image that lives there.
* A [thread](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22thread%22%20is%20in%20computing%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[thread|thread]]-->: a line of execution. Reading and decoding the video happens in threads of their own so the window does not freeze.
  What you touch (widgets) always goes on the [UI thread](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22UI%20thread%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[ui-thread|UI thread]]-->.
* [Drag and drop](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22drag%20and%20drop%22%20mean%3F%20Explain%20it%20in%20plain%20words%2C%20with%20an%20analogy%20and%20a%20short%20example. "Explain it with Google's AI (AI Mode)")<!--[[drag-and-drop|Drag and drop]]-->: `window.onFilesDropped(...)` tells you when someone drops files onto the window.
* `app.after(seconds, function)` runs something **later** on the UI thread. We use it as a clock that repeats.

## 3. The complete code

The file is [`docs/tutorials/code/06-player.cpp`](../../tutorials/code/06-player.cpp).

<!-- example: docs/tutorials/code/06-player.cpp -->
```cpp
#include <uikit/media_player.hpp>  // MediaPlayer lives in its own library (uikit::media)
#include <uikit/uikit.hpp>
using namespace uikit;

// A widget of our own: the "screen" where the video is drawn. It inherits from Widget.
class VideoView : public Widget {
public:
    // Opens a file. Returns true if all went well; otherwise it keeps the reason in message.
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
    MediaPlayer& player() { return m_player; }  // so main() can call play, pause, seek...

    [[nodiscard]] bool expandsContent(Axis) const override { return true; }  // takes all the free space

    // draw() is called every time the window has to be painted.
    void draw(Painter& p) override {
        const Rect r = frame();
        p.fillRect(r, Color::black());
        if (!m_player.isOpen()) {  // no file: a friendly message
            p.drawText(m_message.empty() ? "Drop a video or audio file here" : m_message, r,
                       theme().font(TextStyle::Body), Color::white(), TextAlign::Center);
            return;
        }
        MediaPlayer::Frame frame;
        if (m_player.takeFrame(frame)) {  // is there a new picture due right now?
            if (!m_texture) m_texture = VideoTexture::create();
            if (frame.uploadTo(*m_texture)) m_shown = std::move(frame);  // we upload it to the graphics card
            else m_player.disableZeroCopy();
        }
        if (m_texture && !m_texture->isEmpty()) {
            float w = r.width, h = w / static_cast<float>(m_player.aspect());  // we keep the video's proportions
            if (h > r.height) { h = r.height; w = h * static_cast<float>(m_player.aspect()); }
            p.drawVideo({r.center().x - w / 2, r.center().y - h / 2, w, h}, *m_texture);
        }
        if (m_player.isPlaying() || m_player.isSeeking()) requestAnimationFrame();  // "ask me to draw again very soon"
    }

private:
    MediaPlayer m_player;
    std::shared_ptr<VideoTexture> m_texture;
    MediaPlayer::Frame m_shown;
    std::string m_message;
};

// Turns seconds into "m:ss".
static std::string formatTime(double seconds) {
    int s = static_cast<int>(seconds);
    return std::to_string(s / 60) + ":" + (s % 60 < 10 ? "0" : "") + std::to_string(s % 60);
}

int main(int argc, char** argv) {
    App app("tutorial-player", "es.example.TutorialPlayer");
    app.setDefaultAppearanceMode(AppearanceMode::Dark);
    auto& window = app.createWindow({.title = "Player", .width = 640, .height = 440});

    auto video = Custom<VideoView>();  // our widget inside a "handle"
    auto playButton = Button("Play").style(ButtonStyle::Prominent).disabled();
    auto openButton = Button("Open...");
    auto seekBar = Slider(0.0f, 0.0f, 1.0f).disabled();
    auto timeLabel = Label("0:00 / 0:00").verbatim();

    // Opens a file and enables the controls if it worked.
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
            if (player.ended()) player.seek(0);  // if it ended, start over
            player.play();
            playButton.setTitle("Pause");
        }
    });

    // Moving the slider jumps to that part of the file (the value goes from 0 to 1).
    seekBar.onChange([=](float fraction) {
        MediaPlayer& player = video.node()->player();
        player.seek(fraction * player.duration());
    });

    // The "Open..." button shows the system file chooser. Its answer arrives when the user picks something.
    openButton.onClick([&app, &window, openFile]() mutable {
        app.openFiles({{"Video and audio", "mp4;mkv;webm;mov;avi;mp3;wav;flac;ogg"}, {"All files", "*"}}, false,
                      [openFile](std::vector<std::string> paths) mutable {
                          if (!paths.empty()) openFile(paths.front());
                      },
                      &window);
    });

    // Dragging a file onto the window opens it too.
    window.onFilesDropped([openFile](const std::vector<std::string>& paths) mutable {
        if (!paths.empty()) openFile(paths.front());
    });

    window.setContent(VStack({video,
                              HStack({openButton, playButton, seekBar, timeLabel}).spacing(10).padding(12)})
                          .spacing(0));

    // Every 0.2 seconds we update the slider and the clock. after() runs something later on the UI thread.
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

    if (argc > 1) openFile(argv[1]);  // optional: ./player video.mp4
    return app.run();
}
```

## 4. What it does, step by step

1. **The `VideoView` class.** It is the player's screen. It holds a `MediaPlayer`, a texture (the picture on the GPU) and a
   message. `load()` opens a file and starts playing; if it fails, it keeps the reason to show it.
2. **`draw()`: painting.** uikit calls it every time something has to be drawn. First it fills with black. If there is no file, it writes
   the message in the centre and stops. If there is one, it asks the player "is there a new picture due now?"
   (`takeFrame`), uploads it to the GPU (`uploadTo`) and draws it keeping the video's proportions (`drawVideo`).
3. **Keep asking for drawings.** While playing or seeking (`isPlaying`/`isSeeking`), `requestAnimationFrame()` asks for another drawing.
   When paused it asks for nothing: the app **does not use battery** while nothing happens.
4. **The controls.** In `main` we create buttons, a bar (a `Slider` from 0 to 1) and a clock. They start **disabled**
   (`.disabled()`) because there is no file yet.
5. **`openFile`.** A lambda that opens the file and enables the controls. It is used from three places: the "Open..." button,
   dropping a file and the command-line argument (`./player video.mp4`).
6. **Play/Pause.** If it is playing: pause and the button says "Play". If not: if it already ended it goes back to the start (`seek(0)`) and plays.
7. **Seeking.** Moving the bar calls `seek(fraction × duration)` to jump to that point.
8. **The clock.** `tick` calls itself every 0.2 s with `app.after(0.2, tick)`: it updates the bar and the "m:ss / m:ss" text.
9. **Opening files.** `app.openFiles(...)` shows the system file chooser. It does not wait: when the user picks, uikit calls
   your lambda with the list of paths. An empty list means "cancelled".

## 5. Build and run

This program uses one more library. In `CMakeLists.txt` you must **link** `uikit::media` as well as `uikit::uikit`:

```cmake
cmake_minimum_required(VERSION 3.21)
project(my-player CXX)

find_package(uikit REQUIRED)
add_executable(my-player main.cpp)
target_link_libraries(my-player PRIVATE uikit::uikit uikit::media)
```

```sh
cmake -S . -B build -G Ninja
cmake --build build
./build/my-player                 # opens the empty window; drag a file onto it
./build/my-player my-video.mp4    # or pass it a file directly
```

(We tried exactly this recipe: it builds and starts.) Do not have a video? With `ffmpeg` you can make a five-second one:

```sh
ffmpeg -f lavfi -i testsrc=size=480x270:rate=25:duration=5 -f lavfi -i sine=frequency=440:duration=5 \
       -c:v libx264 -pix_fmt yuv420p -c:a aac -shortest test.mp4
```

## 6. What you will see

With no arguments: a black window with "Drop a video or audio file here" and the controls dimmed.

![The player with no file](../../images/tutorials/06-player.png)

With a file: the video fills the window, the button becomes "Pause", the bar moves and the clock counts. The screenshot above was taken
with the test video (the colourful "test card") made with the command above.

## 7. Try changing...

1. **More formats.** In the `openFiles` filter add `;m4a;opus` to the list of extensions.
2. **Initial volume.** In `load()`, before `m_message.clear();`, write `m_player.setVolume(0.3f);` (from 0 to 1).
3. **A "-10 s" button.** Create `auto back = Button("-10 s").onClick([=]() mutable { MediaPlayer& p = video.node()->player(); p.seek(p.position() > 10 ? p.position() - 10 : 0); });`
   and put it in the `HStack` next to `playButton`.
4. **System mode.** Delete the line `app.setDefaultAppearanceMode(AppearanceMode::Dark);`: now it follows the system light/dark choice.
5. **A finer clock.** Change `0.2` to `0.05` in `app.after`. Can you tell?

(We compiled the first four to make sure they are valid.)

## 8. If something fails

* **The linker says `undefined reference to 'uikit::MediaPlayer::...'`**: `uikit::media` is missing from `target_link_libraries`. We reproduced it by
  removing it. The *compiler* found everything, but the [linker](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22linker%20error%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[linker-error|linker]]--> (the step that joins the pieces) cannot find the code of `MediaPlayer`.
* **`'MediaPlayer' does not name a type`**: `#include <uikit/media_player.hpp>` is missing.
* **The file's error message on screen:** the path is wrong or the format is not recognised. The text comes
  from `m_player.open(path, error)`.
* **You see the picture but hear nothing:** check that your system has an audio device. In automated tests we use
  `SDL_AUDIODRIVER=dummy` ("fake" sound) precisely so as not to make noise.
* **The bar jerks while you drag it:** the clock (`tick`) moves it too; it is normal in this simple version.

## 9. What you have learned

* You can create your own widget by inheriting from `Widget` and drawing in `draw()`.
* `MediaPlayer` plays; you only ask it for pictures and paint them.
* An extra library is linked in CMake with `target_link_libraries`.
* `app.after()` is a simple clock, and `requestAnimationFrame()` is only requested when needed.

← [Tutorial 5](05-settings.md) · [Index](../README.md) · [Tutorial 7: several windows](07-several-windows.md) →
