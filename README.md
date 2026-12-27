# pulsar-uikit

`libuikit`, the Liquid Glass UI toolkit shared by every Pulsar OS application: C++ widgets and layout, an SDL3 +
OpenGL/Vulkan renderer with backdrop-blur glass material, media, i18n, settings and D-Bus services, a C API
(`uikit_c.h`) and Python and Rust bindings. Version 0.5.5.

## Get it

Inside the Pulsar OS monorepo it is a submodule:

```sh
git clone --recurse-submodules git@github.com:Inled-Pulsar-OS/PKG.git      # PKG/pulsar-uikit
# or on its own
git clone git@github.com:Inled-Pulsar-OS/pulsar-uikit.git
```

## Build and test

Dependencies (Arch names): `cmake ninja gettext vulkan-headers glslang wayland-protocols sdl3 freetype2 fontconfig dbus
wayland ffmpeg glib2 gdk-pixbuf2`. The Debian list is in [DEBIAN/control](DEBIAN/control).

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build --output-on-failure   # run inside an isolated session (see tests/isolated-session.sh)
sudo cmake --install build                   # or: ./prepare-assets.sh <staging-dir>
```

CMake switches: `UIKIT_BUILD_APPS` (component gallery), `UIKIT_BUILD_TESTS`, `UIKIT_VULKAN`, `UIKIT_USE_SYSTEM_DEPS`,
`UIKIT_SHARED`, `UIKIT_SANITIZE`. Packaging for Arch and Debian is documented in [docs/packaging.md](docs/packaging.md);
the Arch PKGBUILD is in the PKG repository (`arch/pkgbuilds/pulsar-uikit`).

## Documentation

**New to programming?** The beginner path teaches uikit from zero, with eight small apps, explained concepts and a glossary:
[English](docs/en/README.md) · [Español](docs/es/README.md).

Reference: start at [docs/README.md](docs/README.md): getting started, components, layout, theming, Liquid Glass, jelly effects,
translating, and the [C API and bindings](docs/bindings/README.md). A new app can start from
[templates/hello-app](templates/hello-app). The `applications/component_gallery` app shows every component.

## Licence

[MIT-INLED](https://license.inled.es), see [LICENSE](LICENSE). Third-party components keep their licences
([NOTICE](NOTICE): Ionicons MIT, Inter OFL, MyGo MIT, stb, glad, Wayland protocols). The GPL-3.0 text of the upstream
project this toolkit was forked from is kept in [LICENSES/GPL-3.0.txt](LICENSES/GPL-3.0.txt).
