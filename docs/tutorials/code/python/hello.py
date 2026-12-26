#es: Hola mundo con Python. Ejecútalo con:  python3 hello.py
#en: Hello world with Python. Run it with:  python3 hello.py
from pulsar_uikit import App, Button, Label, TextStyle, VStack  #es: traemos las piezas que usamos   #en: we import the pieces we use


def main() -> int:
    #es: App es el programa entero. "with" garantiza que se limpia al terminar.
    #en: App is the whole program. "with" makes sure it is cleaned up at the end.
    with App("tutorial-python-hello", "es.example.PythonHello") as app:
        #es: Una ventana de 360 x 200 puntos. Lo que creemos dentro del "with" va dentro de ella.
        #en: A window of 360 x 200 points. Whatever we create inside the "with" goes inside it.
        with app.window("Hello", 360, 200):
            with VStack(spacing=12, padding=24):  #es: columna vertical   #en: a vertical column
                Label("Hello, world!", style=TextStyle.TITLE1)  #es: el texto grande   #en: the big text
                Button("Quit", prominent=True, on_click=app.quit)  #es: al pulsarlo, cierra la app   #en: pressing it closes the app
        return app.run()  #es: arranca el bucle de eventos hasta cerrar la ventana   #en: starts the event loop until the window closes


if __name__ == "__main__":  #es: solo si lanzamos este archivo directamente   #en: only when this file is launched directly
    raise SystemExit(main())
