# Your first app, step by step

**What you get from this page:** a window of your own on the screen, built by you from scratch, and an understanding of what every line of the two files that make it does. You will also know how to read the most typical errors.

[Index](../README.md) · [Previous: Install uikit](install.md) · Next: [Tutorial 1, Hello world](../tutorials/01-hello-world.md)

You need uikit installed ([Install uikit](install.md)) and a [terminal](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20using%20Linux%20%28Arch%20or%20Debian%29.%20Explain%20what%20%22terminal%22%20is%2C%20what%20it%20is%20for%20when%20programming%20and%20how%20it%20is%20used%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[terminal|terminal]]-->.

## What we are going to do

A program in [C++](https://www.google.com/search?udm=50&q=I%20want%20to%20learn%20C%2B%2B%20from%20scratch%3A%20what%20is%20%22C%2B%2B%22%2C%20what%20is%20it%20for%3F%20Show%20me%20a%20minimal%20example%20explained%20line%20by%20line. "Explain it with Google's AI (AI Mode)")<!--[[cpp|C++]]--> is not a file you simply "open": first it has to be **built**, that is, your code (text you can read) is translated into an executable file (which the processor understands). A [compiler](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20using%20Linux%20%28Arch%20or%20Debian%29.%20Explain%20what%20%22compiler%22%20is%2C%20what%20it%20is%20for%20when%20programming%20and%20how%20it%20is%20used%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[compiler|compiler]]--> does that. Since a real program has many pieces, we use a tool that conducts the compiler: [CMake](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22CMake%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[cmake|CMake]]-->.

We need two files in a folder:

```
hello/
├── main.cpp          <- your program (what it does)
└── CMakeLists.txt    <- the instructions to build it (how it is built)
```

## Step 1: create the folder

```sh
mkdir hello
cd hello
```

`mkdir` creates a folder and `cd` goes into it. From here on everything happens inside `hello`.

## Step 2: the program, `main.cpp`

Create a file called `main.cpp` with your favourite text editor and paste this. Every line has its comment: whatever comes after `//` is a note for humans, the compiler ignores it.

<!-- example: docs/tutorials/code/01-hello.cpp -->
```cpp
// Tutorial 1: Hello, world. A window with some text.
#include <uikit/uikit.hpp>  // Brings in all of uikit: windows, buttons, text...

using namespace uikit;  // So we can write Label instead of uikit::Label.

int main() {  // Every C++ program starts here.
    // The App is the "conductor": it keeps the windows and listens to the user.
    App app("tutorial-hello", "es.example.TutorialHello");

    // We ask for a window: title and size in points. We get back a reference (&) to it.
    auto& window = app.createWindow({.title = "Hello", .width = 360, .height = 200});

    // Content: a vertical stack with one big text, with 24 points of margin around it.
    window.setContent(VStack({Label("Hello, world!").font(TextStyle::Title1)}).padding(24));

    return app.run();  // Opens the window and waits until you close it. Returns 0 if all went well.
}
```

Summed up in words:

1. `#include <uikit/uikit.hpp>` tells the compiler "I need what uikit defines". It is like opening the box of parts before you start building. A `.hpp` file with definitions is called a [header](https://www.google.com/search?udm=50&q=I%20want%20to%20learn%20C%2B%2B%20from%20scratch%3A%20what%20is%20%22header%22%2C%20what%20is%20it%20for%3F%20Show%20me%20a%20minimal%20example%20explained%20line%20by%20line. "Explain it with Google's AI (AI Mode)")<!--[[header|header]]-->.
2. `using namespace uikit;` saves you from typing `uikit::` in front of each part. A [namespace](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22namespace%22%20mean%20in%20C%2B%2B%3F%20Explain%20it%20step%20by%20step%2C%20with%20a%20real-life%20analogy%20and%20a%20short%20code%20example. "Explain it with Google's AI (AI Mode)")<!--[[namespace|namespace]]--> is a "folder" of names so that two libraries do not clash.
3. `int main()` is the [main function](https://www.google.com/search?udm=50&q=I%20want%20to%20learn%20C%2B%2B%20from%20scratch%3A%20what%20is%20%22main%20function%22%2C%20what%20is%20it%20for%3F%20Show%20me%20a%20minimal%20example%20explained%20line%20by%20line. "Explain it with Google's AI (AI Mode)")<!--[[main-function|main function]]-->: the place where the system starts running your program.
4. `App app(...)` creates the [application](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22application%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[app|application]]--> (one per program).
5. `app.createWindow(...)` creates a [window](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22window%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[window|window]]--> with a title and a size. The values `{.title = ..., .width = ...}` are [designated initializers](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22designated%20initializer%22%20mean%20in%20C%2B%2B%3F%20Explain%20it%20step%20by%20step%2C%20with%20a%20real-life%20analogy%20and%20a%20short%20code%20example. "Explain it with Google's AI (AI Mode)")<!--[[designated-initializer|designated initializers]]-->: you say the name of each option and its value, so it reads by itself.
6. `window.setContent(...)` puts a [widget](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22widget%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[widget|widget]]--> inside the window. Here a `VStack` (vertical stack) holding a `Label` (text) and leaving 24 points of margin (`padding(24)`).
7. `return app.run();` starts the [event loop](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22event%20loop%22%20is%20in%20computing%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[event-loop|event loop]]-->: it opens the window and listens to the mouse and keyboard until you close it. When it ends it returns a number that the system receives as the "exit code" (0 = all went well).

## Step 3: the instructions, `CMakeLists.txt`

Create another file in the same folder, called exactly `CMakeLists.txt` (with those capital letters):

<!-- example: docs/tutorials/first-app/CMakeLists.txt -->
```cmake
# Minimum CMake version that understands this file.
cmake_minimum_required(VERSION 3.21)

# The project name and its language (CXX = C++).
project(hello CXX)

# Look for uikit on the system. REQUIRED: if it is missing, stop with a clear error.
find_package(uikit REQUIRED)

# Create the program "hello" from main.cpp.
add_executable(hello main.cpp)

# Link (join) the program with the uikit library.
target_link_libraries(hello PRIVATE uikit::uikit)
```

Line by line:

* `cmake_minimum_required(VERSION 3.21)`: "this file needs CMake 3.21 or newer". If your CMake is older it says so instead of failing in a strange way.
* `project(hello CXX)`: the project name (`hello`) and its language (`CXX` is what CMake calls C++).
* `find_package(uikit REQUIRED)`: "look for the uikit library on the system". uikit installs a file that CMake knows how to read (the [CMake package](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20using%20Linux%20%28Arch%20or%20Debian%29.%20Explain%20what%20%22find_package%22%20is%2C%20what%20it%20is%20for%20when%20programming%20and%20how%20it%20is%20used%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[find-package|CMake package]]-->); thanks to it CMake learns where the headers and the library are. `REQUIRED` means "if you cannot find it, stop and tell me".
* `add_executable(hello main.cpp)`: "make an [executable](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22executable%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[executable|executable]]--> called `hello` from `main.cpp`". A [CMake target](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22CMake%20target%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[target|CMake target]]--> is each thing CMake knows how to build.
* `target_link_libraries(hello PRIVATE uikit::uikit)`: "join `hello` with the uikit library". That joining is called [linking](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22linking%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[linking|linking]]-->. Without it the program would compile but would not know where `App` or `Label` really are (you will see it in the errors below). `uikit::uikit` is the name of the target uikit defines; `PRIVATE` means the dependency is an internal detail of your program.

Later, when you want to **package** an app (with its icon and its `.desktop` file) there is `uikit_app()`, which does these same things and a bit more. It is explained in [Packaging](../../packaging.md); you do not need it to learn.

## Step 4: configure and build

```sh
cmake -S . -B build -G Ninja
cmake --build build
```

* `cmake -S . -B build -G Ninja` is the **configuration**: CMake reads `CMakeLists.txt`, looks for uikit and creates, in a new folder called `build`, everything needed to build. (`-S .` = the code is here; `-B build` = prepare it in `build`; `-G Ninja` = use [Ninja](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22Ninja%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[ninja|Ninja]]--> to build.) That folder is the [build directory](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20using%20Linux%20%28Arch%20or%20Debian%29.%20Explain%20what%20%22build%20directory%22%20is%2C%20what%20it%20is%20for%20when%20programming%20and%20how%20it%20is%20used%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[build-directory|build directory]]-->; you can delete it whenever you want without losing anything of yours.
* `cmake --build build` is the **build**: it runs the compiler for real.

This is what we got when running it (version numbers and paths will be those of your machine):

```
-- The CXX compiler identification is GNU 16.2.1
-- Detecting CXX compiler ABI info
-- Detecting CXX compiler ABI info - done
-- Check for working CXX compiler: /usr/bin/c++ - skipped
-- Detecting CXX compile features
-- Detecting CXX compile features - done
-- Found PkgConfig: /usr/bin/pkg-config (found version "3.0.11")
-- Found Freetype: /usr/lib/libfreetype.so (found version "2.15.0")
-- Found OpenGL: /usr/lib/libOpenGL.so  found components: OpenGL
-- Checking for module 'wayland-client'
--   Found wayland-client, version 1.26.0
-- Configuring done (0.3s)
-- Generating done (0.0s)
-- Build files have been written to: /home/your-user/hello/build
```

```
[1/2] Building CXX object CMakeFiles/hello.dir/main.cpp.o
[2/2] Linking CXX executable hello
```

The last two lines are the usual two steps: **compiling** (`Building`: `main.cpp` becomes an intermediate `.o` file) and **linking** (`Linking`: that file is joined with the uikit library to get the executable `hello`). The `Found ...` lines are CMake checking the libraries uikit needs.

### If uikit is not on the system

If you installed it into a folder of yours (`~/uikit-local`, see [Install uikit](install.md#4-install-it)), tell CMake where to look:

```sh
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH=$HOME/uikit-local
cmake --build build
```

## Step 5: run it

```sh
./build/hello
```

`./build/hello` means "run the program `hello` that is in the `build` folder". A window opens. Nothing is printed in the terminal while it is open: that is normal; when you close the window the program ends and the cursor comes back.

## What you will see

![The Hello world window: a big text "Hello, world!"](../../images/tutorials/first-app.png)

A window of 360 by 200 points with the text "Hello, world!" in big letters and the close, minimise and maximise buttons. The colours follow your desktop's light or dark mode. (This screenshot comes from the program itself, run in an isolated test session.)

## Typical errors and how to read them

These are real messages: we caused them on purpose and copied them from the screen. Your compiler may show them in your language, and the line numbers depend on your file.

**Golden rule for reading errors:** start with the **first** one. The others are usually its consequence. And look at three things: the file name, the line number (`main.cpp:18:31` = line 18, column 31) and the word `error`.

### 1. CMake cannot find uikit

It happens if uikit is not installed (or you misspell the name). We reproduced it by writing `find_package(uikitt REQUIRED)`:

```
CMake Error at CMakeLists.txt:11 (find_package):
  By not providing "Finduikitt.cmake" in CMAKE_MODULE_PATH this project has
  asked CMake to find a package configuration file provided by "uikitt", but
  CMake did not find one.

  Could not find a package configuration file provided by "uikitt" with any
  of the following names:

    uikittConfig.cmake
    uikitt-config.cmake

  Add the installation prefix of "uikitt" to CMAKE_PREFIX_PATH or set
  "uikitt_DIR" to a directory containing one of the above files.
```

How to read it: `CMakeLists.txt:11` gives the file and the line. The useful sentence is at the end: "Add the installation prefix ... to CMAKE_PREFIX_PATH". Fixes: install uikit, correct the name, or pass `-DCMAKE_PREFIX_PATH=<where you installed it>`.

### 2. A typo in the code

We typed `Lable` instead of `Label`:

```
main.cpp:18:31: error: 'Lable' was not declared in this scope
   18 |     window.setContent(VStack({Lable("Hello, world!").font(TextStyle::Title1)}).padding(24));
      |                               ^~~~~
main.cpp:18:78: error: no matching function for call to 'uikit::VStack::VStack(<brace-enclosed initializer list>)'
```

"was not declared in this scope" = "this word does not exist here". The `^~~~~` points at where. The second error is a chain effect of the first (since `Lable` does not exist, the stack does not know what it receives); do not chase it. Fix the first and build again.

### 3. The `#include` is missing

If the first line is deleted:

```
main.cpp:4:17: error: 'uikit' is not a namespace-name
main.cpp:9:5: error: 'App' was not declared in this scope
main.cpp:13:20: error: 'app' was not declared in this scope
```

It looks like a lot of errors, but the cause is one: without the `#include`, the compiler knows nothing about uikit. When you see many "not declared" errors starting at the first line, look at the `#include`s.

### 4. A semicolon is missing

```
main.cpp:20:21: error: expected ';' before '}' token
   20 |     return app.run()
      |                     ^
      |                     ;
```

The compiler even shows where the `;` goes. Beware: sometimes it points at the line **after** the one where you forgot the `;`.

### 5. The linking is missing

If the `target_link_libraries(...)` line is deleted, the code compiles but cannot be linked:

```
/usr/bin/ld: CMakeFiles/hello.dir/main.cpp.o: in function `main':
main.cpp:(.text+0xa3): undefined reference to `uikit::App::App(std::__cxx11::basic_string<...
/usr/bin/ld: main.cpp:(.text+0x199): undefined reference to `uikit::App::createWindow(uikit::WindowOptions const&)'
```

"undefined reference to" = "the code uses this but I cannot find where it really is". It is a [linker error](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22linker%20error%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[linker-error|linker error]]-->, not a compiler one: the program that joins the pieces did not find the library. Check `target_link_libraries`.

### 6. It builds, but the window does not open

If you run the program where there is no screen (for example over SSH without a graphical session) you will see:

```
uikit: SDL video initialization failed: No available video device
```

It is not a bug in the program: there is nowhere to draw. Run it from your desktop session. More cases in the [FAQ](../help/faq.md).

## Trying it without opening windows on your desktop

Every program in these pages is checked automatically in a private test session (a virtual screen, [Xvfb](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22Xvfb%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[xvfb|Xvfb]]-->, with its own [D-Bus](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22D-Bus%22%20is%20on%20the%20Linux%20desktop%20and%20in%20graphical%20applications%2C%20with%20an%20everyday%20analogy%20and%20no%20jargon. "Explain it with Google's AI (AI Mode)")<!--[[dbus|D-Bus]]--> and a fake home folder) that saves a [screenshot](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22screenshot%22%20is%20on%20Linux%20when%20I%20develop%20programs%2C%20with%20a%20real-life%20analogy%20and%20the%20most%20basic%20example%20commands. "Explain it with Google's AI (AI Mode)")<!--[[screenshot|screenshot]]--> and closes. `docs/tutorials/check.sh` does it, and it also builds the exact project of this page (the `CMakeLists.txt` above is the real file in `docs/tutorials/first-app/`). So if anything in these instructions stopped working, we would know.

## What you have learned

* A program is **built**: from code to executable; CMake directs the process.
* `main.cpp` says what the program does; `CMakeLists.txt` says how to build it.
* A uikit program = one `App` + a window + a tree of widgets + `app.run()`.
* Errors are read starting with the first one, looking at file and line.

Next: [Tutorial 1, Hello world](../tutorials/01-hello-world.md), where we change things in this window.
