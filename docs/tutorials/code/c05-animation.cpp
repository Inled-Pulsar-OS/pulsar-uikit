#include <uikit/uikit.hpp>
using namespace uikit;

//es: Un widget propio con tres puntos que viajan de izquierda a derecha, cada uno con una curva distinta.
//en: A custom widget with three dots travelling left to right, each with a different curve.
class RaceView : public Widget {
public:
    Size measureContent(Size) override { return {400, 120}; }

    //es: Se llama desde el botón. animateTo NO mueve nada ya: solo dice "ve hacia allí con esta transición".
    //en: Called from the button. animateTo moves nothing yet: it only says "go there with this transition".
    void go() {
        m_right = !m_right;
        float target = m_right ? 1.0f : 0.0f;
        m_linear.animateTo(target, now(), Transition{1.0f, Curve::Linear});
        m_ease.animateTo(target, now(), Transition{1.0f, Curve::EaseOut});
        m_spring.animateTo(target, now(), Transition::bouncy(1.0f));
        requestAnimationFrame();                     //es: "necesito dibujar otro fotograma"   //en: "I need another frame"
    }

    void draw(Painter& p) override {
        Rect r = contentRect();
        const Animated<float>* rows[] = {&m_linear, &m_ease, &m_spring};
        for (int i = 0; i < 3; ++i) {
            float y = r.y + 20 + 40.0f * i;
            p.fillRoundedRect({r.x, y - 2, r.width, 4}, 2, theme().colors.fill);
            //es: sample() = "¿dónde está el punto AHORA?" y pide más fotogramas mientras se mueva.
            //en: sample() = "where is the dot RIGHT NOW?" and asks for more frames while it moves.
            float t = sample(*rows[i]);
            p.fillCircle({r.x + 10 + t * (r.width - 20), y}, 10, theme().colors.accent);
        }
    }

private:
    bool m_right = false;
    Animated<float> m_linear{0.0f}, m_ease{0.0f}, m_spring{0.0f};
};

int main() {
    App app("concept-animation", "es.example.ConceptAnimation");
    auto& window = app.createWindow({.title = "Animation", .width = 460, .height = 280});
    auto race = Custom<RaceView>();
    window.setContent(VStack({Label("Linear / ease-out / bouncy"), race,
                              Button("Go!").style(ButtonStyle::Prominent).onClick([race] { race.node()->go(); })})
                          .spacing(12)
                          .padding(24));
    return app.run();
}
