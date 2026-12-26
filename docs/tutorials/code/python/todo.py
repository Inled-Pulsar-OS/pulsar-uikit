#es: Una lista de tareas muy simple. Ejecútalo con:  python3 todo.py
#en: A very simple to-do list. Run it with:  python3 todo.py
from pulsar_uikit import App, Button, HStack, Icon, Label, TextField, TextStyle, VStack


def main() -> int:
    tasks = ["Learn uikit", "Write my first app"]  #es: el estado: una lista de textos   #en: the state: a list of texts
    with App("tutorial-python-todo", "es.example.PythonTodo") as app:
        with app.window("To do", 400, 420):
            with VStack(spacing=12, padding=24):
                Label("To do", style=TextStyle.TITLE1)
                with HStack(spacing=8):
                    field = TextField("New task", fill="x")  #es: fill="x": ocupa todo el ancho libre   #en: fill="x": takes all the free width
                    add = Button("Add", prominent=True)
                rows = VStack(spacing=6)  #es: aquí dibujaremos las tareas   #en: this is where we draw the tasks

        def redraw() -> None:
            #es: Vacía la columna y vuelve a crear una fila por cada tarea.
            #en: Empties the column and creates one row again for each task.
            rows.clear()
            for text in tasks:
                row = HStack(spacing=8)
                row.add(Label(text, verbatim=True, fill="x"))
                done = Button("Done", icon=Icon.CHECKMARK)
                done.on_click(lambda text=text: finish(text))  #es: lambda: una mini-función; text=text recuerda ESTA tarea   #en: lambda: a tiny function; text=text remembers THIS task
                row.add(done)
                rows.add(row)

        def finish(text: str) -> None:
            tasks.remove(text)
            redraw()

        @add.on_click
        def _add() -> None:
            text = field.text.strip()
            if text:
                tasks.append(text)
                field.text = ""
                redraw()

        redraw()
        return app.run()


if __name__ == "__main__":
    raise SystemExit(main())
