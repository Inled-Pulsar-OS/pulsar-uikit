#include <uikit/uikit.hpp>   //es: todo uikit en un solo include   //en: all of uikit in a single include
using namespace uikit;       //es: para escribir Form y no uikit::Form   //en: so we can write Form, not uikit::Form

int main() {
    App app("tutorial-settings", "es.example.TutorialSettings");   //es: el nombre decide dónde se guardan los ajustes   //en: the name decides where the settings are stored
    auto& prefs = app.settings();   //es: la libreta de ajustes de esta app (un archivo en ~/.config/uikit/)   //en: this app's settings notebook (a file in ~/.config/uikit/)

    //es: Leemos lo que se guardó la última vez. El segundo valor es el que se usa la primera vez.
    //en: We read what was saved last time. The second value is used the very first time.
    bool wifi = prefs.getBool("wifi", true);
    float volume = prefs.getFloat("volume", 0.5f);
    int quality = prefs.getInt("quality", 1);
    bool updates = prefs.getBool("updates", false);

    auto& window = app.createWindow({.title = "Settings", .width = 460, .height = 420});

    //es: Una etiqueta que resume el estado. verbatim() = "es un dato, no lo traduzcas".
    //en: A label that sums up the state. verbatim() = "this is data, do not translate it".
    auto summary = Label("").secondary().verbatim();

    const char* qualityNames[] = {"Low", "Medium", "High"};   //es: los nombres de las tres calidades   //en: the names of the three qualities

    //es: Esta función reescribe el resumen con los valores de ahora mismo.
    //en: This function rewrites the summary using the values right now.
    auto showSummary = [&] {
        summary.node()->setText(std::string(wifi ? "Wi-Fi on" : "Wi-Fi off") + "  |  Volume " +
                                std::to_string(static_cast<int>(volume * 100)) + "%  |  Quality " +
                                qualityNames[quality] + "  |  Auto-updates " + (updates ? "on" : "off"));
    };
    showSummary();   //es: la primera vez que se dibuja ya muestra los valores guardados   //en: the first drawing already shows the saved values

    //es: Cada control avisa con onChange. Aquí hacemos tres cosas: guardar la variable, guardarla en el archivo, actualizar el resumen.
    //en: Each control reports with onChange. We do three things: update the variable, save it in the file, refresh the summary.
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

    //es: Un Form es una tarjeta con filas; cada FormRow lleva un título a la izquierda y el control a la derecha.
    //en: A Form is a card made of rows; each FormRow has a title on the left and the control on the right.
    window.setContent(VStack({Form({FormSection("Network", {FormRow("Wi-Fi", wifiSwitch)}),
                                    FormSection("Sound and picture",
                                                {FormRow("Volume", volumeSlider), FormRow("Quality", qualityPicker)}),
                                    FormSection({FormRow("Install updates automatically", updatesBox,
                                                         "Your choices are saved when you close the app")})}),
                              summary})
                          .spacing(16)
                          .padding(24));
    return app.run();   //es: a partir de aquí la app espera a que toques algo   //en: from here the app waits for you to touch something
}
