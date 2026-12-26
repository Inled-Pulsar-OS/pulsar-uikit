#include <uikit/uikit.hpp>
using namespace uikit;

//es: Un widget propio con una animación: un círculo que crece y cambia de color cuando el puntero pasa por encima.
//en: A widget of our own with an animation: a circle that grows and changes colour when the pointer is over it.
class PulseView : public Widget {
public:
    Size measureContent(Size) override { return {110, 80}; }   //es: tamaño que pide   //en: the size it asks for
    [[nodiscard]] bool isInteractive() const override { return true; }

    //es: Se llama cuando el puntero entra o sale. No cambiamos el valor de golpe: pedimos ir hacia él animando.
    //en: Called when the pointer enters or leaves. We do not change the value at once: we ask to move towards it, animated.
    void onHoverChanged(bool hovered) override {
        m_radius.animateTo(hovered ? 32.0f : 18.0f, now(), Transition::spring());
        m_color.animateTo(hovered ? theme().colors.green : theme().colors.accent, now(), Transition::standard());
        requestAnimationFrame();
    }

    //es: sample() da el valor de este instante y pide más fotogramas mientras la animación dure.
    //en: sample() gives the value at this instant and asks for more frames while the animation lasts.
    void draw(Painter& p) override { p.fillCircle(contentRect().center(), sample(m_radius), sample(m_color)); }

private:
    Animated<float> m_radius{18.0f};
    Animated<Color> m_color{theme().colors.accent};
};

int main() {
    App app("tutorial-theme", "es.example.TutorialTheme");
    auto& window = app.createWindow({.title = "Theme and jelly", .width = 560, .height = 520});

    //es: 1) Claro, oscuro o el del sistema. El 0, 1, 2 del control son el orden de la lista.
    //en: 1) Light, dark or the system's. The control's 0, 1, 2 follow the order of the list.
    auto appearance = SegmentedControl({"Light", "Dark", "System"}, 2).onChange([&app](int i) {
        app.setAppearanceMode(i == 0 ? AppearanceMode::Light : i == 1 ? AppearanceMode::Dark : AppearanceMode::System);
    });

    //es: 2) Un botón por cada color de acento de la paleta. accentChoices() trae nombre y color.
    //en: 2) One button for each accent colour in the palette. accentChoices() gives name and colour.
    std::vector<Element> accents;
    for (const AccentChoice& choice : accentChoices())
        accents.push_back(Button(choice.name).controlSize(ControlSize::Small).onClick([&app, c = choice.color] {
            app.setAccentColor(c);
        }));

    //es: 3) Jelly. El botón de prueba cambia según el interruptor y el deslizador (solo para este botón).
    //en: 3) Jelly. The test button changes with the switch and the slider (for this button only).
    auto wobble = Button("Squish me").style(ButtonStyle::Prominent).jelly();
    auto jellyOn = Toggle("Jelly on this button", true).onChange([wobble](bool on) {
        wobble.node()->setJelly(on);
    });
    auto intensity = Slider(1.0f, 0.0f, 1.5f).width(180).onChange([wobble](float v) {
        wobble.node()->setJellyIntensity(v);
    });

    //es: 4) ¿Pide el escritorio menos movimiento? Si sí, jelly y rebotes se apagan solos.
    //en: 4) Does the desktop ask for less motion? If so, jelly and bounces switch off by themselves.
    auto motion = Label(reducedMotion() ? "Reduce motion is ON: everything stays still"
                                        : "Reduce motion is off: animations are welcome")
                      .secondary();

    window.setContent(VStack({Label("Appearance").font(TextStyle::Headline), appearance,
                              Label("Accent colour").font(TextStyle::Headline), HStack(accents).spacing(6),
                              Label("Jelly").font(TextStyle::Headline),
                              HStack({wobble, jellyOn}).spacing(16),
                              HStack({Label("Strength"), intensity}).spacing(10),
                              Label("Animation").font(TextStyle::Headline),
                              HStack({Custom<PulseView>(), Label("Move the pointer over the circle")}).spacing(12),
                              motion})
                          .spacing(10)
                          .padding(24));
    return app.run();
}
