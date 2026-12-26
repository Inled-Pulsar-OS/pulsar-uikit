#include <uikit/uikit.hpp>
using namespace uikit;

int main() {
    App app("tutorial-windows", "es.example.TutorialWindows");

    //es: La ventana principal. autosaveName = "main" hace que la app recuerde su tamaño entre ejecuciones.
    //en: The main window. autosaveName = "main" makes the app remember its size between runs.
    auto& mainWindow = app.createWindow({.title = "Notes", .width = 460, .height = 260, .autosaveName = "main"});

    bool unsaved = false;   //es: ¿hay cambios sin guardar?   //en: are there unsaved changes?
    int opened = 0;         //es: cuántas ventanas extra hemos abierto   //en: how many extra windows we have opened

    //es: Una ventana de diálogo: sin barra de título, tú pones los botones. Le pasamos el mensaje y qué hacer al aceptar.
    //en: A dialog window: no title bar, you provide the buttons. We pass the message and what to do when accepted.
    auto askDialog = [&app](std::string question, std::function<void()> onYes) {
        auto& d = app.createWindow({.title = "Question", .width = 320, .height = 120, .resizable = false, .dialog = true});
        d.setContent(VStack({Label(question).font(TextStyle::Headline).verbatim(),
                             HStack({Spacer(), Button("Cancel").onClick([&d] { d.close(); }),
                                     Button("Discard").style(ButtonStyle::Destructive).onClick([&d, onYes] {
                                         onYes();     //es: hacemos lo que se pidió...   //en: we do what was asked...
                                         d.close();   //es: ...y cerramos el diálogo (siempre al final, la ventana se destruye)   //en: ...and close the dialog (always last, the window is destroyed)
                                     })})
                                 .spacing(8)})
                         .spacing(16)
                         .padding(20));
    };

    //es: El texto de la nota. Cada vez que cambia, marcamos "sin guardar" y lo avisamos en el título.
    //en: The note's text. Every time it changes we mark "unsaved" and say so in the title.
    auto note = TextField("Write something, then try to close the window").onChange([&](const std::string&) {
        unsaved = true;
        mainWindow.setTitle("Notes - edited");
    });

    mainWindow.setContent(
        VStack({note,
                HStack({Button("New window").onClick([&] {
                            //es: Una ventana normal, con su barra de título. Se puede cerrar sola.
                            //en: A normal window, with its title bar. It can be closed on its own.
                            auto& w = app.createWindow({.title = "Extra window " + std::to_string(++opened), .width = 300, .height = 160});
                            w.setContent(VStack({Label("I am another window").font(TextStyle::Headline),
                                                 Label("Close me; the app keeps running.").secondary()})
                                             .spacing(8)
                                             .padding(24));
                        }),
                        Button("Save").onClick([&] {
                            unsaved = false;
                            mainWindow.setTitle("Notes");
                        })})
                    .spacing(8)})
            .spacing(12)
            .padding(24));

    //es: Se llama cuando el usuario intenta cerrar la ventana. Devolver false = "no cierres todavía".
    //en: Called when the user tries to close the window. Returning false = "do not close yet".
    mainWindow.onCloseRequested([&] {
        if (!unsaved) return true;
        askDialog("Discard your changes?", [&] {
            unsaved = false;
            mainWindow.close();   //es: close() directamente nunca se veta   //en: close() itself is never vetoed
        });
        return false;
    });

    //es: Cuando la ventana principal se ha cerrado del todo, terminamos la app (aunque queden ventanas extra).
    //en: When the main window has really closed, we end the app (even if extra windows remain).
    mainWindow.onClosed([&app] { app.quit(); });

    return app.run();
}
