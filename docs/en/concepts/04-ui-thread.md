# The UI thread

**What you will understand:** why an app "freezes", and how to do slow work without hanging the window.

## What a thread is

A [thread](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20%22thread%22%20is%20in%20computing%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[thread|thread]]--> is a line of work inside a program. A simple program has just one: it does one thing, then another, then another. Imagine a restaurant with **a single waiter who also cooks**: if he starts a 10-minute stew, nobody else gets served.

With several threads it is like having several employees: one serves the tables while another cooks.

## The UI thread

In uikit **everything to do with the screen is done by a single thread**: the one that calls `app.run()`. It is the [UI thread](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22UI%20thread%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[ui-thread|UI thread]]-->. It handles clicks, measures, draws... So:

* If you give it slow work (downloading a file, calculating for 3 seconds), the window **freezes**: it can neither draw nor answer clicks meanwhile.
* Widgets **are not built to be touched by two threads at once**. If you do it you may get broken text, a crash... or nothing, which is worse, because it fails "sometimes". This is called a [data race](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20a%20data%20race%20between%20threads%20is%20in%20programming%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[data-race|data race]]-->.

The golden rule:

> Slow work in another thread. Widgets only from the UI thread.

## How to get from a thread back to the UI thread

A worker thread cannot change a Label directly, but it can **leave a note** for the UI thread: "when you have a moment, do this". That note is `app.post(function)` ([post](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22post%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[post|post]]-->). It is like the waiter's order box: you leave the order and he serves it as soon as he can.

* `app.post(f)`: runs `f` on the UI thread as soon as possible. **It is the only uikit call that may be made from another thread.**
* `app.after(seconds, f)`: runs `f` on the UI thread after a while (useful as a timer).

## The code

<!-- example: docs/tutorials/code/c04-thread.cpp -->
```cpp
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

    // A NEW THREAD does the slow work. Here we only pretend it takes a while (sleeping 0.4 s).
    std::thread worker([&app, status, detail] {
        std::this_thread::sleep_for(std::chrono::milliseconds(400));
        int result = 6 * 7;  // the "result" of the work
        // We do NOT touch the Label from here! We ask the UI thread to do it: post().
        app.post([status, detail, result] {
            status.node()->setText("Done: the answer is " + std::to_string(result));
            detail.node()->setText("This line was written by the UI thread.");
        });
    });

    // after() schedules something for later, also on the UI thread.
    app.after(0.1, [detail] { detail.node()->setText("(app.after ran 0.1 s later, on the UI thread)"); });

    int code = app.run();
    worker.join();  // wait for the thread before leaving
    return code;
}
```

![The window while the thread works: a spinner and the text "Working in the background..."](../../images/tutorials/c04-thread.png)

What happens:

1. The main thread builds the window and starts `worker` (the new thread). It carries on without waiting.
2. `worker` sleeps 0.4 s (pretending to work). Meanwhile the window works normally: the spinner turns and you can move the window.
3. When it finishes, `worker` does not touch the `Label`: it calls `app.post(...)`. The function inside runs on the UI thread and only then changes the texts. After 0.4 s you will see "Done: the answer is 42".
4. When `app.run()` ends, `worker.join()` waits for the thread to finish before leaving (otherwise the program complains).

Note the [capture](https://www.google.com/search?udm=50&q=I%20want%20to%20learn%20C%2B%2B%20from%20scratch%3A%20what%20is%20%22capture%22%2C%20what%20is%20it%20for%3F%20Show%20me%20a%20minimal%20example%20explained%20line%20by%20line. "Explain it with Google's AI (AI Mode)")<!--[[capture|capture]]--> `[status, detail, result]`: copies of the handles and of the result, not references to local variables that could disappear.

## Typical mistakes

* **Calling `setText` from the worker thread.** It works "sometimes". Always use `post`.
* **Blocking the UI thread with `sleep`.** If in an `onClick` you do `std::this_thread::sleep_for(3s)`, the window freezes for 3 seconds.
* **Capturing by reference a local variable of a function that already returned**: the thread uses it when it no longer exists. Capture by copy.

## Reference

[Concepts: threads](../../concepts.md#threads).

## Try changing

Put `milliseconds(3000)` instead of 400: the window stays alive for 3 s (drag it, press its close button...) and the text changes at the end. Tested: it compiles and starts. Also think about what would happen with that `sleep_for` inside an `onClick` instead of in a thread: the window would freeze!

---
[Previous: state and events](03-state-and-events.md) · [Index](../README.md) · Next: [Animation](05-animation.md)
