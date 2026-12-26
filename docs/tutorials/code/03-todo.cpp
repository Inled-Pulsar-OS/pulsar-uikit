//es: Tutorial 3: Lista de tareas. Añadir, marcar y quitar tareas.
//en: Tutorial 3: To-do list. Add, tick and remove tasks.
#include <memory>
#include <string>
#include <vector>

#include <uikit/uikit.hpp>

using namespace uikit;

//es: Una tarea: su texto y si está hecha. Un "struct" agrupa datos que van juntos.
//en: A task: its text and whether it is done. A "struct" groups data that belongs together.
struct Task {
    std::string text;
    bool done = false;
};

//es: Cuenta cuántas tareas faltan y escribe la frase del pie.
//en: Counts how many tasks are left and writes the footer sentence.
std::string pendingText(const std::vector<Task>& tasks) {
    int pending = 0;
    for (const Task& t : tasks)  //es: bucle "para cada tarea t"  //en: loop "for each task t"
        if (!t.done) ++pending;
    return std::to_string(pending) + " pending";
}

int main() {
    App app("tutorial-todo", "es.example.TutorialTodo");
    auto& window = app.createWindow({.title = "To-do", .width = 380, .height = 440});

    //es: El ESTADO: una lista (std::vector) de tareas. Dos de ejemplo para no empezar vacíos.
    //en: The STATE: a list (std::vector) of tasks. Two examples so we do not start empty.
    //es: shared_ptr: la lista vive mientras la use algún callback (así no hay riesgos al cerrar).
    //en: shared_ptr: the list lives as long as any callback uses it (so closing is safe).
    auto tasks = std::make_shared<std::vector<Task>>(std::vector<Task>{{"Learn uikit", true}, {"Build my first app", false}});

    //es: La columna de tareas, vacía por ahora; la rellenará la función rebuild().
    //en: The column of tasks, empty for now; the rebuild() function will fill it.
    auto column = VStack({}).spacing(4);
    auto input = TextField("New task");
    auto status = Label("").secondary().verbatim();

    //es: rebuild borra las filas y las crea otra vez a partir de la lista. Es lo más simple: "dibuja de nuevo desde los datos".
    //en: rebuild deletes the rows and creates them again from the list. It is the simplest way: "redraw from the data".
    auto rebuild = [tasks, column, status]() mutable {
        column.clear();  //es: quita todas las filas viejas  //en: remove all the old rows
        for (std::size_t i = 0; i < tasks->size(); ++i) {  //es: un bucle: repite para cada tarea  //en: a loop: repeat for every task
            //es: Una casilla por tarea. Al marcarla, guardamos el cambio en la lista y actualizamos el pie.
            //en: One checkbox per task. When ticked, we save the change in the list and update the footer.
            column.add(Checkbox((*tasks)[i].text, (*tasks)[i].done).onChange([tasks, status, i](bool on) mutable {
                (*tasks)[i].done = on;
                status.setText(pendingText(*tasks));
            }));
        }
        status.setText(pendingText(*tasks));
    };

    //es: Añadir: coge el texto, si no está vacío lo añade, vacía la caja y redibuja.
    //en: Add: take the text, if it is not empty add it, clear the box and redraw.
    auto add = [tasks, input, rebuild]() mutable {
        if (input.value().empty()) return;
        tasks->push_back({input.value(), false});
        input.setText("");
        rebuild();
    };
    input.onSubmit([add](const std::string&) mutable { add(); });  //es: pulsar Enter también añade  //en: pressing Enter also adds

    //es: Quitar hechas: std::erase_if borra de la lista todas las tareas que cumplan la condición.
    //en: Remove done: std::erase_if deletes from the list every task that meets the condition.
    auto clearDone = Button("Remove done").onClick([tasks, rebuild]() mutable {
        std::erase_if(*tasks, [](const Task& t) { return t.done; });
        rebuild();
    });

    rebuild();  //es: primer dibujado  //en: first drawing

    window.setContent(VStack({HStack({input, Button("Add").style(ButtonStyle::Prominent).onClick(add)}).spacing(8),
                              ScrollView(column).height(250), HStack({status, Spacer(), clearDone})})
                          .spacing(12)
                          .padding(20));
    return app.run();
}
