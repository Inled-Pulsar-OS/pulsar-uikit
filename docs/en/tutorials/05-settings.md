# Tutorial 5: A settings screen

**What you will build:** a settings window like the ones in any operating system, with switches, sliders and
checkboxes, that **remembers your choices** even after you close the app and open it again.

![The settings screen with a Wi-Fi switch, a volume slider and a quality selector](../../images/tutorials/05-settings.png)

## 1. Goal

We will build four settings (Wi-Fi, volume, quality and automatic updates), a summary line that changes while you touch the
controls, and the trick that makes everything **get saved in a file**. It is the skeleton of almost any real app.

## 2. New concepts

* A [Form](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22Form%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[form|Form]]--> is a card with neatly ordered rows. Each row (`FormRow`) has a title on the left and a control on the right. It is the
  style of the "System Settings" panels.
* A [switch (Toggle)](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22Toggle%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[toggle|switch (Toggle)]]--> is a two-state button: on or off, like a light switch.
* A [Slider](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22Slider%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[slider|Slider]]--> lets you pick a number by dragging a knob along a bar.
* A [segmented control](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22SegmentedControl%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[segmented-control|segmented control]]--> is a row of buttons stuck together where only one is selected.
* A [Checkbox](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22Checkbox%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[checkbox|Checkbox]]--> is a little square you tick or untick.
* [Settings](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22settings%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[settings|Settings]]--> are a small notebook where the app jots things down ("volume = 0.8") to remember them next time.
  Saving something so it survives closing the program is called **persisting** it (making it *persistent*). Without it the program
  forgets everything when it closes, just like variables: they live in memory, and memory is wiped when the program ends.
* A [callback](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22callback%22%20mean%3F%20Explain%20it%20in%20plain%20words%2C%20with%20an%20analogy%20and%20a%20short%20example. "Explain it with Google's AI (AI Mode)")<!--[[callback|callback]]--> and a [lambda](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22lambda%22%20mean%20in%20C%2B%2B%3F%20Explain%20it%20step%20by%20step%2C%20with%20a%20real-life%20analogy%20and%20a%20short%20code%20example. "Explain it with Google's AI (AI Mode)")<!--[[lambda|lambda]]--> appeared in tutorial 2: a function you hand over so it is called when something happens. Here every
  control has an `onChange` ("on change") that takes the lambda.
* A [capture](https://www.google.com/search?udm=50&q=I%20want%20to%20learn%20C%2B%2B%20from%20scratch%3A%20what%20is%20%22capture%22%2C%20what%20is%20it%20for%3F%20Show%20me%20a%20minimal%20example%20explained%20line%20by%20line. "Explain it with Google's AI (AI Mode)")<!--[[capture|capture]]--> `[&]` says "the lambda may use and change the variables outside". It is safe here because
  those variables live in `main`, which does not end until the app closes.

## 3. The complete code

The file is [`docs/tutorials/code/05-settings.cpp`](../../tutorials/code/05-settings.cpp).

<!-- example: docs/tutorials/code/05-settings.cpp -->
```cpp
#include <uikit/uikit.hpp>  // all of uikit in a single include
using namespace uikit;  // so we can write Form, not uikit::Form

int main() {
    App app("tutorial-settings", "es.example.TutorialSettings");  // the name decides where the settings are stored
    auto& prefs = app.settings();  // this app's settings notebook (a file in ~/.config/uikit/)

    // We read what was saved last time. The second value is used the very first time.
    bool wifi = prefs.getBool("wifi", true);
    float volume = prefs.getFloat("volume", 0.5f);
    int quality = prefs.getInt("quality", 1);
    bool updates = prefs.getBool("updates", false);

    auto& window = app.createWindow({.title = "Settings", .width = 460, .height = 420});

    // A label that sums up the state. verbatim() = "this is data, do not translate it".
    auto summary = Label("").secondary().verbatim();

    const char* qualityNames[] = {"Low", "Medium", "High"};  // the names of the three qualities

    // This function rewrites the summary using the values right now.
    auto showSummary = [&] {
        summary.node()->setText(std::string(wifi ? "Wi-Fi on" : "Wi-Fi off") + "  |  Volume " +
                                std::to_string(static_cast<int>(volume * 100)) + "%  |  Quality " +
                                qualityNames[quality] + "  |  Auto-updates " + (updates ? "on" : "off"));
    };
    showSummary();  // the first drawing already shows the saved values

    // Each control reports with onChange. We do three things: update the variable, save it in the file, refresh the summary.
    auto wifiSwitch = Toggle("", wifi).onChange([&](bool on) {
        wifi = on;
        prefs.set("wifi", on);
        showSummary();
    });
    auto volumeSlider = Slider(volume, 0.0f, 1.0f).width(160).onChange([&](float v) {
        volume = v;
        prefs.set("volume", v);
        showSummary();
    });
    auto qualityPicker = SegmentedControl({"Low", "Medium", "High"}, quality).onChange([&](int index) {
        quality = index;
        prefs.set("quality", index);
        showSummary();
    });
    auto updatesBox = Checkbox("", updates).onChange([&](bool on) {
        updates = on;
        prefs.set("updates", on);
        showSummary();
    });

    // A Form is a card made of rows; each FormRow has a title on the left and the control on the right.
    window.setContent(VStack({Form({FormSection("Network", {FormRow("Wi-Fi", wifiSwitch)}),
                                    FormSection("Sound and picture",
                                                {FormRow("Volume", volumeSlider), FormRow("Quality", qualityPicker)}),
                                    FormSection({FormRow("Install updates automatically", updatesBox,
                                                         "Your choices are saved when you close the app")})}),
                              summary})
                          .spacing(16)
                          .padding(24));
    return app.run();  // from here the app waits for you to touch something
}
```

## 4. What it does, step by step

1. **Create the app and open the notebook.** `app.settings()` gives you the settings object. Behind it there is a text file at
   `~/.config/uikit/tutorial-settings/settings.conf` (the name comes from the first text you gave to `App`). If it
   does not exist, it is created for you.
2. **Read what was saved.** `getBool("wifi", true)` means: "give me the `wifi` setting; if it does not exist yet, use `true`". There are
   `getBool`, `getInt`, `getFloat`, `getDouble` and `getString`. That is why the first time you run the app you see the defaults
   and the following times you see your own values.
3. **A summary function.** `showSummary` is a lambda that rewrites the label's text from the variables. We call it once at the start and then
   from every control.
4. **Four controls, one pattern.** Every `onChange` does the same three things: (a) updates the variable, (b) saves it with
   `prefs.set("key", value)`, (c) calls `showSummary()`. Changing the widget does **not** change your variable by magic:
   you decide what happens in the callback.
5. **The form.** `Form({...})` takes sections; each `FormSection("Title", {rows})` groups rows. A row has a
   title, the control and, if you want, a small subtitle. Notice that the same control can be kept in a variable
   (`wifiSwitch`) and placed afterwards wherever it fits.
6. **Run.** `app.run()` waits for you to touch things. Settings are written shortly after every change and on exit,
   so you never have to "save" by hand.

> **Analogy.** The app is a cook with a bad memory. The settings notebook is the cook's book of favourite recipes:
> every time you change something it is written down, and the first thing done at the start of the day is reading the book.

## 5. Build and run

From your project folder (see [tutorial 1](01-hello-world.md) to create it), with the code saved as `main.cpp`:

```sh
cmake -S . -B build -G Ninja
cmake --build build
./build/my-settings
```

And the minimal `CMakeLists.txt` is:

```cmake
cmake_minimum_required(VERSION 3.21)
project(my-settings CXX)

find_package(uikit REQUIRED)
add_executable(my-settings main.cpp)
target_link_libraries(my-settings PRIVATE uikit::uikit)
```

If you prefer to build all the tutorials of the repository at once: `docs/tutorials/check.sh` builds them and checks they start
in a private graphical session.

## 6. What you will see

A "Network" card with the Wi-Fi switch, a "Sound and picture" card with volume and quality, a third one with the
updates checkbox and, below, the summary in grey. Move the slider and the summary changes at the same time.

Close the app, open it again and you will see your values. Here is the real proof: in a test environment we moved the
volume to 80 % and the quality to "High", closed it, and the second run started like this:

![The second run shows Volume 80% and Quality High](../../images/tutorials/05-settings-restored.png)

> Fun fact: when an app runs just to take a screenshot (`UIKIT_SCREENSHOT`), uikit does **not** write the settings, so as not
> to mess up yours. In normal use they are saved.

## 7. Try changing...

1. **Add a setting.** Below the updates section add
   `FormSection({FormRow("Notifications", Toggle("", prefs.getBool("notify", true)).onChange([&](bool on) { prefs.set("notify", on); }))})`.
   It is a new setting saved with the key `notify`.
2. **Slider steps.** Change `Slider(volume, 0.0f, 1.0f).width(160)` to `Slider(volume, 0.0f, 1.0f).step(0.05f).width(160)`:
   the volume will jump in 5 % steps.
3. **A language picker.** In the sound section add
   `FormRow("Language", Picker({"English", "Español"}, prefs.getInt("lang", 0)).onChange([&](int i) { prefs.set("lang", i); }))`.
   A `Picker` is a drop-down menu.
4. **Start from scratch.** Change the default volume (`0.5f`) to `0.8f` and run again: nothing changes, because a value is already
   saved and the saved one wins. Delete the file `~/.config/uikit/tutorial-settings/settings.conf` (with the app closed) and open it again.
5. **Open the file.** It is plain text: open it with an editor and look at `volume = 0.8...`.

(Changes 1 to 3 were really compiled to make sure they work.)

## 8. If something fails

* **"I change the default volume and nothing changes."** A saved value already exists and it wins. Delete `settings.conf` (see above).
* **"Nothing is saved."** Check you are not running with `UIKIT_SCREENSHOT` set (screenshot mode, read-only) and that the app
  closes normally (not with `kill -9`), because changes are written shortly after they happen and on exit.
* **Error `assignment of read-only variable 'wifi'`**: you wrote `[=]` instead of `[&]` in the capture. With `[=]` the lambda works on a
  read-only **copy**; with `[&]` it uses the original variable and can change it. (You will also see a second error about
  `Settings` and a "deleted function": it is the same problem, it tries to copy the settings object, which cannot be copied.) We reproduced
  it that way. When there are many errors, read **the first one**.
* **The summary looks cut off:** the window is narrow. Increase `.width` in `createWindow`.
* **A key that the app already uses:** uikit stores `appearance`, `accent` and `window.*` in the same file. Do not use those names.

## 9. What you have learned

* A `Form` arranges controls in rows with a title, and controls have an `onChange`.
* Settings are **read** with `getXxx(key, default)` and **saved** with `set(key, value)`.
* Persisting means writing to a file so the data survives closing the app.
* One pattern works for every control: variable, setting, summary.

← [Tutorial 4](04-unit-converter.md) · [Index](../README.md) · [Tutorial 6: a player](06-player.md) →
