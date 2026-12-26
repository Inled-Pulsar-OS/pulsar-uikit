#es: Un contador: un botón cambia una variable y actualizamos el texto. Ejecútalo con:  python3 counter.py
#en: A counter: a button changes a variable and we update the text. Run it with:  python3 counter.py
from pulsar_uikit import App, Button, HStack, Icon, Label, TextStyle, VStack


def main() -> int:
    count = 0  #es: el ESTADO: el número que mostramos   #en: the STATE: the number we show
    with App("tutorial-python-counter", "es.example.PythonCounter") as app:
        with app.window("Counter", 320, 220):
            with VStack(spacing=16, padding=24, align=("center", "center")):
                label = Label("0", style=TextStyle.LARGE_TITLE, verbatim=True)  #es: verbatim: es un dato, no se traduce   #en: verbatim: it is data, never translated
                with HStack(spacing=8):
                    minus = Button("Subtract", icon=Icon.MINUS)
                    plus = Button("Add", icon=Icon.PLUS, prominent=True)
                reset = Button("Reset", tooltip="Back to zero", enabled=False)  #es: empieza desactivado   #en: starts disabled

        def show() -> None:
            #es: Pone en pantalla lo que dice la variable.
            #en: Puts on screen what the variable says.
            label.text = str(count)
            reset.enabled = count != 0

        @plus.on_click  #es: "decorador": registra la función de abajo como respuesta al clic   #en: a "decorator": registers the function below as the click answer
        def _add() -> None:
            nonlocal count  #es: queremos cambiar la variable de fuera, no crear otra   #en: we want to change the outer variable, not create a new one
            count += 1
            show()

        @minus.on_click
        def _subtract() -> None:
            nonlocal count
            count -= 1
            show()

        @reset.on_click
        def _reset() -> None:
            nonlocal count
            count = 0
            show()

        show()
        return app.run()


if __name__ == "__main__":
    raise SystemExit(main())
