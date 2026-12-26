# Packaging

> Reference page. New to programming? Start with the [beginner path](en/README.md) (English) or the [ruta para principiantes](es/README.md) (español); every technical word links to the [glossary](en/glossary.md).

## Your app

1. A `CMakeLists.txt` with `find_package(uikit REQUIRED)` and `uikit_app(...)`, see [getting started](getting-started.md).
2. `data/<id>.desktop` and `data/<id>.svg`, see [app identity](app-identity.md).
3. Runtime dependency: the `pulsar-uikit` package (it brings [SDL3](https://www.google.com/search?udm=50&q=I%27m%20not%20an%20expert%3A%20what%20is%20%22SDL3%22%20in%20the%20world%20of%20desktop%20applications%20and%20graphics%3F%20Tell%20me%20with%20a%20simple%20analogy. "Explain it with Google's AI (AI Mode)")<!--[[sdl3|SDL3]]-->, FreeType, fontconfig, [FFmpeg](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20using%20Linux%20%28Arch%20or%20Debian%29.%20Explain%20what%20%22FFmpeg%22%20is%2C%20what%20it%20is%20for%20when%20programming%20and%20how%20it%20is%20used%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[ffmpeg|FFmpeg]]--> libraries, GLib,
   gdk-pixbuf). Nothing from the toolkit is copied into your app.
4. Translations: install `.mo` files to `/usr/share/locale/<lang>/LC_MESSAGES/<domain>.mo`, see [translating](translating.md).

Build recipe used by every Pulsar app (`prepare-assets.sh` staging a `DESTDIR`):

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr
cmake --build build
DESTDIR="$PWD/staging" cmake --install build
```

### Arch Linux `PKGBUILD`

```bash
pkgname=notes
pkgver=1.0.0
pkgrel=1
pkgdesc="Write and organise notes"
arch=('x86_64')
url="https://example.org/notes"
license=('custom:MIT-INLED')           # your own licence; works derived from uikit itself must be MIT-INLED (see NOTICE)
depends=('pulsar-uikit' 'glibc' 'gcc-libs' 'hicolor-icon-theme')
makedepends=('cmake' 'ninja' 'gettext')
source=("$pkgname-$pkgver.tar.gz")
sha256sums=('SKIP')

build() {
    cmake -S "$pkgname-$pkgver" -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr
    cmake --build build
}

package() {
    DESTDIR="$pkgdir" cmake --install build
    for po in "$pkgname-$pkgver"/po/*.po; do
        lang=$(basename "$po" .po)
        install -d "$pkgdir/usr/share/locale/$lang/LC_MESSAGES"
        msgfmt "$po" -o "$pkgdir/usr/share/locale/$lang/LC_MESSAGES/notes.mo"
    done
}
```

### Debian `DEBIAN/control` (binary package built from a staging directory)

```
Package: notes
Version: 1.0.0
Section: utils
Priority: optional
Architecture: amd64
Maintainer: Your Name <you@example.org>
Depends: pulsar-uikit, libc6, libstdc++6, hicolor-icon-theme
Recommends: libvulkan1
Description: Write and organise notes
 A Liquid Glass note-taking app built on uikit.
```

Create the package with `dpkg-deb --build staging notes_1.0.0_amd64.deb` after running `cmake --install` into
`staging/` and copying `DEBIAN/control` next to `usr/`. The headers needed to build against uikit ship in the
`pulsar-uikit` package itself (no separate `-dev`), so a build chroot needs only that package plus [CMake](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22CMake%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[cmake|CMake]]--> and a compiler.

## Packaging uikit itself (maintainers)

* `pulsar-uikit` ships `libuikit.so.0`, `libuikit_media.so.0`, headers in `/usr/include/uikit` and the CMake package
  `/usr/lib/cmake/uikit` (which provides `uikit_app()`).
* Inside the PKG repository: `arch/package-and-deploy.sh pulsar-uikit` for Arch, `debian-chroot-build.sh pulsar-uikit`
  for Debian (list `pulsar-uikit` first when building several packages).
* Bump the library's **major [SONAME](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22soname%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[soname|SONAME]]-->** only when the [ABI](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20using%20Linux%20%28Arch%20or%20Debian%29.%20Explain%20what%20%22ABI%22%20is%2C%20what%20it%20is%20for%20when%20programming%20and%20how%20it%20is%20used%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[abi|ABI]]--> breaks; apps then need a rebuild. Adding functions or
  enumerators at the end of an enum does not break source compatibility.
* `libuikit` is MIT-INLED; its upstream (Forma, GPL-3.0) and third-party notices are in `NOTICE`.
* Optional CMake switches when building the library: `UIKIT_BUILD_APPS` (component gallery), `UIKIT_BUILD_TESTS`,
  `UIKIT_VULKAN` ([Vulkan](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22Vulkan%22%20is%20on%20the%20Linux%20desktop%20and%20in%20graphical%20applications%2C%20with%20an%20everyday%20analogy%20and%20no%20jargon. "Explain it with Google's AI (AI Mode)")<!--[[vulkan|Vulkan]]--> backend), `UIKIT_USE_SYSTEM_DEPS`, `UIKIT_SHARED`, `UIKIT_SANITIZE`.
