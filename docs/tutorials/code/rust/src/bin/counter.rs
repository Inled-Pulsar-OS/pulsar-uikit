//es: Un contador. Ejecútalo con:  cargo run --bin counter
//en: A counter. Run it with:  cargo run --bin counter
use std::cell::Cell;
use std::rc::Rc;

use pulsar_uikit::*;

fn main() -> Result<()> {
    let app = App::new("tutorial-rust-counter", Some("es.example.RustCounter"))?;
    //es: El estado. Rc = varios dueños a la vez; Cell = se puede cambiar el número aunque lo compartan.
    //en: The state. Rc = several owners at once; Cell = the number can change even though it is shared.
    let count = Rc::new(Cell::new(0i64));
    let label = Label::new("0")?.style(TextStyle::LargeTitle).verbatim();
    let plus = Button::new("Add")?.icon(Icon::Plus).prominent();
    let minus = Button::new("Subtract")?.icon(Icon::Minus);
    let reset = Button::new("Reset")?.tooltip("Back to zero").enabled(false);

    //es: "show" pone en pantalla el número. Cada closure se queda con su propia copia (clone) de lo que usa.
    //en: "show" puts the number on screen. Each closure keeps its own copy (clone) of what it uses.
    let show = {
        let (count, label, reset) = (count.clone(), label.clone(), reset.clone());
        move || {
            let _ = label.set_text(&count.get().to_string());
            let _ = reset.set_enabled(count.get() != 0);
        }
    };
    //es: "change" fabrica un closure para cada botón: suma delta, o vuelve a cero si delta es 0.
    //en: "change" makes a closure for each button: adds delta, or goes back to zero if delta is 0.
    let change = |delta: i64| {
        let (count, show) = (count.clone(), show.clone());
        move || {
            count.set(if delta == 0 { 0 } else { count.get() + delta });
            show();
        }
    };
    let plus = plus.on_click(change(1));
    let minus = minus.on_click(change(-1));
    let reset = reset.on_click(change(0));

    let ui = VStack::new()?
        .spacing(16.0)
        .padding(24.0)
        .align(HAlign::Center, VAlign::Center)
        .child(&label)
        .child(HStack::new()?.spacing(8.0).child(&minus).child(&plus))
        .child(&reset);
    let _window = app.window("Counter").size(320, 220).content(ui).build()?;
    std::process::exit(app.run());
}
