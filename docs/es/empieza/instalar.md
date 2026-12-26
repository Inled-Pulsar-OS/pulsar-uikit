# Instalar uikit

**Lo que te llevas de esta página:** uikit instalado en tu ordenador, ya sea desde un paquete (lo más fácil) o compilándolo tú, y una forma de comprobar que funciona.

[Índice](../README.md) · [Anterior: Qué es uikit](que-es-uikit.md) · Siguiente: [Tu primera app](primera-app.md)

## Antes de nada: tres palabras

* La [terminal](https://www.google.com/search?udm=50&q=Soy%20principiante%20y%20uso%20Linux%20%28Arch%20o%20Debian%29.%20Expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABterminal%C2%BB%2C%20para%20qu%C3%A9%20sirve%20al%20programar%20y%20c%C3%B3mo%20se%20usa%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[terminal|terminal]]--> es una ventana donde en vez de hacer clic escribes órdenes. Se abre buscando "Terminal" (o "Konsole", "Console"...) en tu menú de aplicaciones. Cada orden de estas páginas está en un recuadro gris: la escribes (o la copias) y pulsas Intro.
* La [intérprete de órdenes](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABint%C3%A9rprete%20de%20%C3%B3rdenes%C2%BB%20en%20Linux%20cuando%20desarrollo%20programas%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20los%20comandos%20m%C3%A1s%20b%C3%A1sicos%20de%20ejemplo. "Explícamelo con la IA de Google (AI Mode)")<!--[[shell|intérprete de órdenes]]--> es el programa que está dentro de la terminal y que entiende lo que escribes (casi siempre se llama `bash`).
* `sudo` delante de una orden significa "ejecútala con permisos de administrador". Pide tu contraseña (al teclearla no se ve nada, es normal). Instalar programas en todo el sistema necesita [permisos de administrador](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABpermisos%20de%20administrador%C2%BB%20en%20Linux%20cuando%20desarrollo%20programas%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20los%20comandos%20m%C3%A1s%20b%C3%A1sicos%20de%20ejemplo. "Explícamelo con la IA de Google (AI Mode)")<!--[[root-privileges|permisos de administrador]]-->. No lo uses con órdenes que no entiendas, y no copies un bloque entero sin leerlo: una orden con `sudo` puede cambiar tu sistema.

## ¿Ya tienes Pulsar OS?

Entonces uikit **ya está instalado**: viene con el sistema como el paquete `pulsar-uikit`. Salta a [Comprobar que funciona](#comprobar-que-funciona).

## Opción A: instalar el paquete (recomendado)

Un [gestor de paquetes](https://www.google.com/search?udm=50&q=Soy%20principiante%20y%20uso%20Linux%20%28Arch%20o%20Debian%29.%20Expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABgestor%20de%20paquetes%C2%BB%2C%20para%20qu%C3%A9%20sirve%20al%20programar%20y%20c%C3%B3mo%20se%20usa%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[package-manager|gestor de paquetes]]--> es la "tienda de aplicaciones" de la terminal: descarga programas ya compilados y se encarga de lo que necesitan. En Arch se llama [pacman](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABpacman%C2%BB%20en%20Linux%20cuando%20desarrollo%20programas%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20los%20comandos%20m%C3%A1s%20b%C3%A1sicos%20de%20ejemplo. "Explícamelo con la IA de Google (AI Mode)")<!--[[pacman|pacman]]--> y en Debian/Ubuntu [apt](https://www.google.com/search?udm=50&q=Soy%20principiante%20y%20uso%20Linux%20%28Arch%20o%20Debian%29.%20Expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABapt%C2%BB%2C%20para%20qu%C3%A9%20sirve%20al%20programar%20y%20c%C3%B3mo%20se%20usa%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[apt|apt]]-->. uikit está en el repositorio de paquetes de Pulsar OS, `apt.inled.es`.

Un aviso que da la propia web del repositorio: por los bloqueos de internet vigentes en España, el acceso puede estar restringido según tu proveedor; la web recomienda Tor o Cloudflare WARP en ese caso.

### Arch Linux

Añade el repositorio, importa su clave de firma (para que pacman se fíe de los paquetes), actualiza la lista e instala:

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

Qué hace cada paso: el primero añade tres líneas a `/etc/pacman.conf` (la lista de repositorios) si no estaban ya; el segundo y el tercero guardan y aceptan la clave; `pacman -Syu pulsar-uikit` refresca la lista de paquetes, actualiza el sistema e instala el paquete (en Arch no se recomienda refrescar la lista sin actualizar el resto, por eso va todo junto). Son las instrucciones de la propia web del repositorio (`https://apt.inled.es`); si algún día cambian, manda esa web. (Hay también una rama `unstable`, con `[inled-unstable]` en vez de `[inled]` y `arch/unstable/$arch`.)

### Debian y Ubuntu

```sh
wget -qO- https://apt.inled.es/archive.key | gpg --dearmor | sudo tee /usr/share/keyrings/inled-archive-keyring.gpg > /dev/null
echo "deb [signed-by=/usr/share/keyrings/inled-archive-keyring.gpg] https://apt.inled.es stable main" | sudo tee /etc/apt/sources.list.d/inled.list
sudo apt update
sudo apt install pulsar-uikit
```

La primera línea descarga la clave y la guarda; la segunda apunta apt al repositorio (`stable` es la rama estable; existe también `unstable`); `apt update` refresca la lista; `apt install` instala. El paquete de Debian está construido contra Debian 13 ("trixie") o parecido (depende de `libavformat61`), así que en una versión más antigua puede no instalarse: en ese caso usa la opción B.

El paquete trae todo lo necesario para **programar** con uikit (cabeceras, librería y paquete de CMake): no hay un paquete `-dev` aparte.

## Opción B: compilarlo tú desde el código fuente

Sirve si tu sistema no tiene el paquete o quieres probar la última versión. "Compilar" es convertir el código (texto) en el programa que se ejecuta; lo hace el [compilador](https://www.google.com/search?udm=50&q=Soy%20principiante%20y%20uso%20Linux%20%28Arch%20o%20Debian%29.%20Expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABcompilador%C2%BB%2C%20para%20qu%C3%A9%20sirve%20al%20programar%20y%20c%C3%B3mo%20se%20usa%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[compiler|compilador]]--> guiado por [cmake](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABcmake%C2%BB%20en%20Linux%20cuando%20desarrollo%20programas%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20los%20comandos%20m%C3%A1s%20b%C3%A1sicos%20de%20ejemplo. "Explícamelo con la IA de Google (AI Mode)")<!--[[cmake|cmake]]--> y [ninja](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABninja%C2%BB%20en%20Linux%20cuando%20desarrollo%20programas%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20los%20comandos%20m%C3%A1s%20b%C3%A1sicos%20de%20ejemplo. "Explícamelo con la IA de Google (AI Mode)")<!--[[ninja|ninja]]-->. Tardará unos minutos.

### 1. Instala las herramientas y dependencias

Las [dependencias](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABdependencia%C2%BB%20en%20Linux%20cuando%20desarrollo%20programas%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20los%20comandos%20m%C3%A1s%20b%C3%A1sicos%20de%20ejemplo. "Explícamelo con la IA de Google (AI Mode)")<!--[[dependency|dependencias]]--> son las librerías de otros que uikit usa por debajo (para dibujar, para texto, para vídeo...). La lista sale de `CMakeLists.txt`, de `cmake/UIKitDependencies.cmake` y del `PKGBUILD` del paquete.

**Arch** (todos estos nombres los hemos comprobado en los repositorios oficiales):

```sh
sudo pacman -S --needed base-devel git cmake ninja gettext pkgconf vulkan-headers glslang \
    wayland-protocols sdl3 freetype2 fontconfig dbus wayland ffmpeg glib2 gdk-pixbuf2 libglvnd
```

**Debian / Ubuntu** (nombres habituales en versiones recientes; pueden variar entre versiones: si `apt` dice que no encuentra uno, búscalo con `apt search nombre`):

```sh
sudo apt install build-essential git cmake ninja-build gettext pkg-config libvulkan-dev glslang-tools \
    wayland-protocols libwayland-dev libsdl3-dev libfreetype-dev libfontconfig-dev libdbus-1-dev \
    libavformat-dev libavcodec-dev libswscale-dev libswresample-dev libavutil-dev \
    libglib2.0-dev libgdk-pixbuf-2.0-dev libgl-dev libopengl-dev
```

Si tu versión de Debian aún no tiene `libsdl3-dev`, quítalo de la lista y no pases `-DUIKIT_USE_SYSTEM_DEPS=ON` en el paso 3: CMake descargará SDL3 por su cuenta (necesita internet y las dependencias de SDL).

### 2. Descarga el código

`git clone` descarga una copia del [repositorio](https://www.google.com/search?udm=50&q=Soy%20principiante%20y%20uso%20Linux%20%28Arch%20o%20Debian%29.%20Expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABrepositorio%C2%BB%2C%20para%20qu%C3%A9%20sirve%20al%20programar%20y%20c%C3%B3mo%20se%20usa%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[repository|repositorio]]--> usando [git](https://www.google.com/search?udm=50&q=Expl%C3%ADcame%20como%20si%20fuera%20principiante%20qu%C3%A9%20es%20%C2%ABgit%C2%BB%20en%20Linux%20cuando%20desarrollo%20programas%2C%20con%20una%20analog%C3%ADa%20de%20la%20vida%20diaria%20y%20los%20comandos%20m%C3%A1s%20b%C3%A1sicos%20de%20ejemplo. "Explícamelo con la IA de Google (AI Mode)")<!--[[git|git]]-->:

```sh
git clone git@github.com:Inled-Pulsar-OS/pulsar-uikit.git
cd pulsar-uikit
```

Honestidad: ese repositorio es **privado por ahora**; necesitas que te den acceso y tener tu clave SSH en GitHub. `cd` significa "entra en esta carpeta".

### 3. Configura y compila

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DUIKIT_USE_SYSTEM_DEPS=ON -DUIKIT_BUILD_APPS=ON
cmake --build build -j
```

* `-S .`: el código fuente está aquí (la carpeta actual).
* `-B build`: prepara todo en una carpeta nueva llamada `build` (el [directorio de compilación](https://www.google.com/search?udm=50&q=Soy%20principiante%20y%20uso%20Linux%20%28Arch%20o%20Debian%29.%20Expl%C3%ADcame%20qu%C3%A9%20es%20%C2%ABcarpeta%20de%20compilaci%C3%B3n%C2%BB%2C%20para%20qu%C3%A9%20sirve%20al%20programar%20y%20c%C3%B3mo%20se%20usa%2C%20con%20una%20analog%C3%ADa%20cotidiana%20y%20un%20ejemplo%20muy%20sencillo. "Explícamelo con la IA de Google (AI Mode)")<!--[[build-directory|directorio de compilación]]-->), para no ensuciar el código.
* `-G Ninja`: usa Ninja para compilar.
* `-DCMAKE_BUILD_TYPE=Release`: compila optimizado (más rápido al ejecutarse).
* `-DUIKIT_USE_SYSTEM_DEPS=ON`: usa las librerías del sistema que instalaste en vez de descargarlas.
* `-DUIKIT_BUILD_APPS=ON`: compila también la galería (`uikit-gallery`).
* `--build build -j`: compila usando todos los núcleos del procesador.

### 4. Instálalo

La forma más limpia, **sin `sudo` y sin tocar el sistema**, es instalarlo en una carpeta tuya:

```sh
cmake --install build --prefix ~/uikit-local
```

Cuando compiles una app, le dirás a CMake dónde buscar con `-DCMAKE_PREFIX_PATH=~/uikit-local` (lo vemos en [Tu primera app](primera-app.md#si-uikit-no-está-en-el-sistema)). El programa que compiles recordará dónde está la librería, así que no hace falta configurar nada más. Si prefieres instalarlo para todo el sistema: `sudo cmake --install build` (va a `/usr/local`).

Todo lo de este apartado lo hemos ejecutado de verdad (con las dependencias del sistema de Arch): configurar, compilar, instalar en una carpeta propia, compilar encima el programa de la primera app y arrancar la galería en una sesión aislada. La lista de paquetes de Debian no la hemos podido probar en una máquina Debian.

## Comprobar que funciona

Mira que existen los archivos que uikit instala:

```sh
ls /usr/include/uikit/uikit.hpp
ls /usr/lib/cmake/uikit
```

La primera es la "cabecera": la puerta de entrada que incluirás en tu código. La segunda es lo que permite a CMake encontrar uikit. Si lo instalaste en `~/uikit-local`, busca ahí (`~/uikit-local/include/uikit/uikit.hpp`).

Para saber si el paquete está instalado: `pacman -Q pulsar-uikit` (Arch) o `dpkg -s pulsar-uikit` (Debian).

La prueba definitiva es compilar y ejecutar tu primera app: [siguiente página](primera-app.md).

## Si algo falla

* **`pacman` dice que no encuentra el paquete `pulsar-uikit`**: el repositorio `[inled]` no está en `/etc/pacman.conf` o no has refrescado la lista (`sudo pacman -Syu`) después de añadirlo.
* **Error de firma (`signature is unknown trust`)**: falta importar o aceptar la clave (los dos comandos `pacman-key`).
* **`Could NOT find ...` al configurar con CMake**: falta una dependencia del paso 1; el mensaje dice cuál. Instálala y repite el comando `cmake -S . -B build ...`.
* **`git clone` dice `Permission denied (publickey)`**: no tienes acceso al repositorio privado o tu clave SSH no está en GitHub.

Más problemas habituales en [Preguntas frecuentes](../ayuda/preguntas-frecuentes.md).
