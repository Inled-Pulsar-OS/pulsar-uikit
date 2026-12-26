#include <uikit/uikit.hpp>
#include <chrono>
#include <string>
#include <thread>
using namespace uikit;

int main() {
    App app("concept-thread", "es.example.ConceptThread");
    auto& window = app.createWindow({.title = "The UI thread", .width = 440, .height = 170});

    auto status = Label("Working in the background...").font(TextStyle::Title3);
    auto detail = Label("The window stays responsive meanwhile.").secondary();
    auto spinner = ProgressSpinner().frame(24, 24);
    window.setContent(VStack({HStack({spinner, status}).spacing(10), detail}).spacing(12).padding(24));

    //es: Un HILO NUEVO hace el trabajo lento. Aquí solo simulamos que tarda (dormir 0,4 s).
    //en: A NEW THREAD does the slow work. Here we only pretend it takes a while (sleeping 0.4 s).
    std::thread worker([&app, status, detail] {
        std::this_thread::sleep_for(std::chrono::milliseconds(400));
        int result = 6 * 7;                          //es: el "resultado" del trabajo   //en: the "result" of the work
        //es: ¡No tocamos el Label desde aquí! Pedimos al hilo de la interfaz que lo haga: post().
        //en: We do NOT touch the Label from here! We ask the UI thread to do it: post().
        app.post([status, detail, result] {
            status.node()->setText("Done: the answer is " + std::to_string(result));
            detail.node()->setText("This line was written by the UI thread.");
        });
    });

    //es: after() programa algo para dentro de un rato, también en el hilo de la interfaz.
    //en: after() schedules something for later, also on the UI thread.
    app.after(0.1, [detail] { detail.node()->setText("(app.after ran 0.1 s later, on the UI thread)"); });

    int code = app.run();
    worker.join();                                   //es: esperamos al hilo antes de salir   //en: wait for the thread before leaving
    return code;
}
