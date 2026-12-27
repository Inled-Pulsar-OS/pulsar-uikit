#pragma once

#include <string>

namespace gallery {

struct Options {
    std::string page;        ///< --page <id>
    std::string screenshot;  ///< --screenshot <file.png>: render the page, save it, quit
    std::string appearance;  ///< --appearance light|dark
    std::string accent;      ///< --accent <name from the macOS palette>
    std::string language;    ///< --lang <code>
    bool bare = false;       ///< --bare: only the page (no sidebar or toolbar), for documentation images
    bool noJelly = false;    ///< --no-jelly
    bool hold = false;       ///< --hold: sliders and switches stay in their held (glass thumb) state, for captures
    double releaseAfter = 0; ///< --release-after <s>: let go of them after this long (captures the way back)
    int width = 0;           ///< --size WxH
    int height = 0;
    double delay = 0.6;      ///< --delay <seconds> before a screenshot
    bool fromCommandLine = false;
};

/// Creates the window and runs the event loop.
int runGallery(const Options& options);

}  // namespace gallery
