# Media

> Reference page. New to programming? Start with the [beginner path](en/README.md) (English) or the [ruta para principiantes](es/README.md) (español); every technical word links to the [glossary](en/glossary.md).

Program: [`examples/media_player.cpp`](examples/media_player.cpp) (video file as the first argument; click to pause).

Link `uikit::media` for the [FFmpeg](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20using%20Linux%20%28Arch%20or%20Debian%29.%20Explain%20what%20%22FFmpeg%22%20is%2C%20what%20it%20is%20for%20when%20programming%20and%20how%20it%20is%20used%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[ffmpeg|FFmpeg]]-->-based player:

```cmake
target_link_libraries(myplayer PRIVATE uikit::uikit uikit::media)
```

```cpp
#include <uikit/media_player.hpp>   // MediaPlayer
#include <uikit/audio.hpp>          // AudioOutput
#include <uikit/video.hpp>          // VideoTexture, VideoColor (also pulled in by uikit.hpp)
```

The header only forward-declares FFmpeg types, so applications do not need FFmpeg headers unless they use FFmpeg
themselves.

## `MediaPlayer`

Demuxing, video decoding and audio decoding each run on their own thread; the [UI thread](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22UI%20thread%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[ui-thread|UI thread]]--> asks every frame for "the
frame to show now". Audio is the master clock (wall clock for silent files). Hardware decoding (VA-API zero-copy
through dma-buf, CUDA, [Vulkan](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22Vulkan%22%20is%20on%20the%20Linux%20desktop%20and%20in%20graphical%20applications%2C%20with%20an%20everyday%20analogy%20and%20no%20jargon. "Explain it with Google's AI (AI Mode)")<!--[[vulkan|Vulkan]]-->, VDPAU) is used when available; `UIKIT_HWDEC=auto|none|vaapi|cuda|vulkan|vdpau`
overrides it.

| Call | Meaning |
|---|---|
| `open(path, error)` → `bool` | opens a file and starts buffering (paused); `error` gets a readable message |
| `close()`, `isOpen()` | |
| `play()`, `pause()`, `isPlaying()` | |
| `seek(seconds)` | accurate seek; `isSeeking()` is true until the first new frame arrived |
| `position()`, `duration()`, `ended()` | seconds |
| `setVolume(0..1)` | |
| `hasVideo()`, `hasAudio()`, `width()`, `height()`, `aspect()`, `frameRate()`, `title()`, `codecDescription()`, `decoderDescription()`, `droppedFrames()` | stream info |
| `takeFrame(Frame&)` | the frame due at the current clock, if it differs from the last one returned |
| `Frame::uploadTo(VideoTexture&)` | uploads or, for dma-buf frames, imports zero-copy; UI thread |
| `setHardwareDecoding(bool)`, `disableZeroCopy()` | choose the decode path |

Drawing pattern (from the example): in `draw()`, `takeFrame` → `uploadTo` into a `VideoTexture` → keep the `Frame`
alive while it is displayed → `painter.drawVideo(rect, texture)` → `requestAnimationFrame()` while playing or
seeking. If `uploadTo` returns `false`, call `disableZeroCopy()` so later frames come through system memory.

## `VideoTexture` and `Painter::drawVideo`

`VideoTexture::create()` makes a GPU texture; `uploadI420`, `uploadNV12`, and `importDmaBuf` fill it, and
`Painter::drawVideo(rect, texture, radii, opacity)` draws it with YUV→RGB conversion in the shader (`VideoColor{matrix, fullRange}`
selects the YUV matrix and range). UI thread only. Use this directly if you decode video yourself.

## `AudioOutput`

`AudioOutput(sampleRate = 48000, channels = 2)` streams interleaved float PCM to the default playback device:
`write(span<const float>)` ([thread-safe](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22thread%22%20is%20in%20computing%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[thread|thread-safe]]-->), `queuedSeconds()`, `pause()/resume()`, `clear()`, `setVolume()`.
`isOpen()` is false when no device could be opened.

## Testing without sound

When you run media programs in a test session, set `SDL_AUDIODRIVER=dummy` so nothing reaches the real sound
device; `examples/check.sh` does.
