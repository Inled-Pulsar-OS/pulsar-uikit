# Install uikit

**What you get from this page:** uikit installed on your computer, either from a package (the easy way) or built by yourself, and a way to check that it works.

[Index](../README.md) · [Previous: What is uikit](what-is-uikit.md) · Next: [Your first app](first-app.md)

## First, three words

* The [terminal](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20using%20Linux%20%28Arch%20or%20Debian%29.%20Explain%20what%20%22terminal%22%20is%2C%20what%20it%20is%20for%20when%20programming%20and%20how%20it%20is%20used%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[terminal|terminal]]--> is a window where, instead of clicking, you type commands. Open it by searching for "Terminal" (or "Konsole", "Console"...) in your application menu. Every command in these pages is in a grey box: you type it and press Enter.
* The [shell](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22shell%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[shell|shell]]--> is the program inside the terminal that understands what you type (usually called `bash`).
* `sudo` in front of a command means "run it with administrator rights". It asks for your password (you will not see it as you type, that is normal). Installing programs system-wide needs [administrator rights](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22root%20privileges%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[root-privileges|administrator rights]]-->. Do not use it with commands you do not understand, and do not paste a whole block without reading it: a `sudo` command can change your system.

## Do you already have Pulsar OS?

Then uikit is **already installed**: it comes with the system as the package `pulsar-uikit`. Jump to [Check that it works](#check-that-it-works).

## Option A: install the package (recommended)

A [package manager](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20using%20Linux%20%28Arch%20or%20Debian%29.%20Explain%20what%20%22package%20manager%22%20is%2C%20what%20it%20is%20for%20when%20programming%20and%20how%20it%20is%20used%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[package-manager|package manager]]--> is the "app store" of the terminal: it downloads ready-made programs and takes care of what they need. On Arch it is called [pacman](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22pacman%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[pacman|pacman]]--> and on Debian/Ubuntu [apt](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20using%20Linux%20%28Arch%20or%20Debian%29.%20Explain%20what%20%22apt%22%20is%2C%20what%20it%20is%20for%20when%20programming%20and%20how%20it%20is%20used%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[apt|apt]]-->. uikit lives in the Pulsar OS package repository, `apt.inled.es`.

A warning given by the repository's own website: because of the internet blocks currently in force in Spain, access may be restricted depending on your provider; the site recommends Tor or Cloudflare WARP in that case.

### Arch Linux

Add the repository, import its signing key (so pacman trusts the packages), refresh the list and install:

```sh
grep -q '^\[inled\]' /etc/pacman.conf || sudo tee -a /etc/pacman.conf <<'EOF'
[inled]
SigLevel = PackageRequired
Server = https://apt.inled.es/arch/stable/$arch
EOF
curl -s https://apt.inled.es/archive.key | sudo pacman-key -a -
sudo pacman-key --lsign-key 89F828A9675B63CD0077CE9965AA57CF36E2018F
sudo pacman -Syu pulsar-uikit
```

What each step does: the first adds three lines to `/etc/pacman.conf` (the list of repositories) if they were not there; the second and third store and accept the key; `pacman -Syu pulsar-uikit` refreshes the package list, updates the system and installs the package (on Arch, refreshing the list without upgrading everything else is discouraged, hence all in one). These are the instructions of the repository's own website (`https://apt.inled.es`); if they ever change, that website wins. (There is also an `unstable` branch: use `[inled-unstable]` instead of `[inled]` and `arch/unstable/$arch`.)

### Debian and Ubuntu

```sh
wget -qO- https://apt.inled.es/archive.key | gpg --dearmor | sudo tee /usr/share/keyrings/inled-archive-keyring.gpg > /dev/null
echo "deb [signed-by=/usr/share/keyrings/inled-archive-keyring.gpg] https://apt.inled.es stable main" | sudo tee /etc/apt/sources.list.d/inled.list
sudo apt update
sudo apt install pulsar-uikit
```

The first line downloads the key and stores it; the second points apt at the repository (`stable` is the stable branch; there is also `unstable`); `apt update` refreshes the list; `apt install` installs. The Debian package is built against Debian 13 ("trixie") or similar (it depends on `libavformat61`), so on an older release it may not install: use option B then.

The package carries everything needed to **program** with uikit (headers, library and CMake package): there is no separate `-dev` package.

## Option B: build it yourself from the source code

Use it if your system has no package or you want the latest version. "Building" is turning the code (text) into the program that runs; the [compiler](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20using%20Linux%20%28Arch%20or%20Debian%29.%20Explain%20what%20%22compiler%22%20is%2C%20what%20it%20is%20for%20when%20programming%20and%20how%20it%20is%20used%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[compiler|compiler]]--> does it, guided by [CMake](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22CMake%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[cmake|CMake]]--> and [Ninja](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22Ninja%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[ninja|Ninja]]-->. It takes a few minutes.

### 1. Install the tools and dependencies

[Dependencies](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22dependency%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[dependency|Dependencies]]--> are other people's libraries that uikit uses underneath (for drawing, text, video...). The list comes from `CMakeLists.txt`, `cmake/UIKitDependencies.cmake` and the package's `PKGBUILD`.

**Arch** (we checked every one of these names in the official repositories):

```sh
sudo pacman -S --needed base-devel git cmake ninja gettext pkgconf vulkan-headers glslang \
    wayland-protocols sdl3 freetype2 fontconfig dbus wayland ffmpeg glib2 gdk-pixbuf2 libglvnd
```

**Debian / Ubuntu** (usual names on recent releases; they can vary between releases: if `apt` says it cannot find one, look it up with `apt search name`):

```sh
sudo apt install build-essential git cmake ninja-build gettext pkg-config libvulkan-dev glslang-tools \
    wayland-protocols libwayland-dev libsdl3-dev libfreetype-dev libfontconfig-dev libdbus-1-dev \
    libavformat-dev libavcodec-dev libswscale-dev libswresample-dev libavutil-dev \
    libglib2.0-dev libgdk-pixbuf-2.0-dev libgl-dev libopengl-dev
```

If your Debian release does not have `libsdl3-dev` yet, drop it from the list and do not pass `-DUIKIT_USE_SYSTEM_DEPS=ON` in step 3: CMake will download SDL3 by itself (it needs internet and SDL's own dependencies).

### 2. Download the code

`git clone` downloads a copy of the [repository](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20using%20Linux%20%28Arch%20or%20Debian%29.%20Explain%20what%20%22repository%22%20is%2C%20what%20it%20is%20for%20when%20programming%20and%20how%20it%20is%20used%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[repository|repository]]--> using [git](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22git%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[git|git]]-->:

```sh
git clone git@github.com:Inled-Pulsar-OS/pulsar-uikit.git
cd pulsar-uikit
```

To be honest: that repository is **private for now**; you need to be given access and have your SSH key on GitHub. `cd` means "go into this folder".

### 3. Configure and build

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DUIKIT_USE_SYSTEM_DEPS=ON -DUIKIT_BUILD_APPS=ON
cmake --build build -j
```

* `-S .`: the source code is here (the current folder).
* `-B build`: prepare everything in a new folder called `build` (the [build directory](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20using%20Linux%20%28Arch%20or%20Debian%29.%20Explain%20what%20%22build%20directory%22%20is%2C%20what%20it%20is%20for%20when%20programming%20and%20how%20it%20is%20used%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[build-directory|build directory]]-->), so the code stays clean.
* `-G Ninja`: use Ninja to build.
* `-DCMAKE_BUILD_TYPE=Release`: build optimised (faster when it runs).
* `-DUIKIT_USE_SYSTEM_DEPS=ON`: use the system libraries you installed instead of downloading them.
* `-DUIKIT_BUILD_APPS=ON`: also build the gallery (`uikit-gallery`).
* `--build build -j`: build using all the processor cores.

### 4. Install it

The cleanest way, **without `sudo` and without touching the system**, is to install it into a folder of yours:

```sh
cmake --install build --prefix ~/uikit-local
```

When you build an app you will tell CMake where to look with `-DCMAKE_PREFIX_PATH=~/uikit-local` (see [Your first app](first-app.md#if-uikit-is-not-on-the-system)). The program you build remembers where the library is, so nothing else needs configuring. If you prefer a system-wide install: `sudo cmake --install build` (it goes to `/usr/local`).

Everything in this section was really executed (with the system dependencies of Arch): configure, build, install into a private folder, build the first-app program on top of it and start the gallery in an isolated session. We could not test the Debian package list on a Debian machine.

## Check that it works

See that the files uikit installs exist:

```sh
ls /usr/include/uikit/uikit.hpp
ls /usr/lib/cmake/uikit
```

The first is the "header": the front door you will include in your code. The second is what lets CMake find uikit. If you installed into `~/uikit-local`, look there (`~/uikit-local/include/uikit/uikit.hpp`).

To know whether the package is installed: `pacman -Q pulsar-uikit` (Arch) or `dpkg -s pulsar-uikit` (Debian).

The definitive test is building and running your first app: [next page](first-app.md).

## If something fails

* **`pacman` says it cannot find the package `pulsar-uikit`**: the `[inled]` repository is not in `/etc/pacman.conf` or you did not refresh the list (`sudo pacman -Syu`) after adding it.
* **Signature error (`signature is unknown trust`)**: the key still has to be imported or accepted (the two `pacman-key` commands).
* **`Could NOT find ...` when configuring with CMake**: a dependency from step 1 is missing; the message tells you which. Install it and repeat the `cmake -S . -B build ...` command.
* **`git clone` says `Permission denied (publickey)`**: you do not have access to the private repository or your SSH key is not on GitHub.

More common problems in the [FAQ](../help/faq.md).
