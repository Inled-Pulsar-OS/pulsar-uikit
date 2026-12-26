//es: Hola mundo con Rust. Ejecútalo con:  cargo run --bin hello
//en: Hello world with Rust. Run it with:  cargo run --bin hello
use pulsar_uikit::*; //es: trae App, Label, Button, VStack...   //en: brings in App, Label, Button, VStack...

//es: Result<()> significa "o todo va bien, o te devuelvo un Error". El signo ? de abajo pasa el error hacia arriba.
//en: Result<()> means "either all goes well, or I give you back an Error". The ? sign below passes the error upwards.
fn main() -> Result<()> {
    let app = App::new("tutorial-rust-hello", Some("es.example.RustHello"))?; //es: el programa entero   //en: the whole program
    let quit = app.handle(); //es: un "mando a distancia" de la app que el botón puede guardar   //en: a "remote control" for the app that the button can keep
    let title = Label::new("Hello, world!")?.style(TextStyle::Title1); //es: cada .método() ajusta el widget   //en: each .method() tunes the widget
    let button = Button::new("Quit")?.prominent().on_click(move || {
        //es: esto es un closure: una función sin nombre; "move" le da a ella el mando
        //en: this is a closure: a function without a name; "move" hands it the remote control
        let _ = quit.quit(0);
    });
    let ui = VStack::new()?.spacing(12.0).padding(24.0).child(&title).child(&button); //es: la columna   //en: the column
    let _window = app.window("Hello").size(360, 200).content(ui).build()?; //es: la ventana; vive mientras exista _window   //en: the window; it lives while _window exists
    std::process::exit(app.run()); //es: bucle de eventos hasta cerrar la ventana   //en: event loop until the window closes
}
