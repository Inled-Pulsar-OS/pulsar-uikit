# Tutorial 3: To-do list

**What you will get:** an app where you type tasks, add them to a list, tick them as done and delete the done ones.
You will learn to handle **lists of data** and to **redraw the screen from them**.

![The to-do list with two tasks, one ticked](../../images/tutorials/03-todo.png)

## 1. Goal

A text box with an **Add** button, a list of checkboxes (one per task), the count "1 pending" and a **Remove done** button.

## 2. New concepts

* A [text field (TextField)](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22TextField%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[text-field|text field (TextField)]]--> is a widget where the user types. It tells you when the text changes or when
  Enter is pressed.
* A [Checkbox](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22Checkbox%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[checkbox|Checkbox]]--> is a little square you tick and untick, with some text next to it.
* A [ScrollView](https://www.google.com/search?udm=50&q=I%27m%20a%20beginner%20at%20GUI%20programming%20with%20C%2B%2B.%20What%20is%20%22ScrollView%22%20%28in%20a%20widget%20library%20such%20as%20uikit%29%20and%20what%20is%20it%20used%20for%3F%20Give%20me%20an%20everyday%20analogy%20and%20a%20minimal%20example. "Explain it with Google's AI (AI Mode)")<!--[[scroll-view|ScrollView]]--> is a "porthole" that shows only part of something bigger and lets you slide it (with 50
  tasks they do not all fit: it scrolls).
* A [vector (std::vector)](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22std%3A%3Avector%22%20mean%20in%20C%2B%2B%3F%20Explain%20it%20step%20by%20step%2C%20with%20a%20real-life%20analogy%20and%20a%20short%20code%20example. "Explain it with Google's AI (AI Mode)")<!--[[std-vector|vector (std::vector)]]--> is a list that grows: it keeps many elements of the same type, one after another.
* A [struct](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20complete%20beginner%20what%20%22struct%22%20is%20in%20C%2B%2B%20programming%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[struct|struct]]--> groups several pieces of data that belong together: here, the task text and whether it is done.
* A [loop](https://www.google.com/search?udm=50&q=I%20want%20to%20learn%20C%2B%2B%20from%20scratch%3A%20what%20is%20%22loop%22%2C%20what%20is%20it%20for%3F%20Show%20me%20a%20minimal%20example%20explained%20line%20by%20line. "Explain it with Google's AI (AI Mode)")<!--[[loop|loop]]--> repeats a piece of code several times: here, "for each task in the list".
* A [shared_ptr](https://www.google.com/search?udm=50&q=I%20want%20to%20learn%20C%2B%2B%20from%20scratch%3A%20what%20is%20%22std%3A%3Ashared_ptr%22%2C%20what%20is%20it%20for%3F%20Show%20me%20a%20minimal%20example%20explained%20line%20by%20line. "Explain it with Google's AI (AI Mode)")<!--[[shared-ptr|shared_ptr]]--> is a "shared pointer": a piece of data that stays alive while **anyone** uses it. We use it so
  the list does not disappear while the buttons still need it.
* [if](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22conditional%22%20mean%20in%20C%2B%2B%3F%20Explain%20it%20step%20by%20step%2C%20with%20a%20real-life%20analogy%20and%20a%20short%20code%20example. "Explain it with Google's AI (AI Mode)")<!--[[if-else|if]]--> is a decision: "if this happens, do that".

## 3. The complete code

The file is [`docs/tutorials/code/03-todo.cpp`](../../tutorials/code/03-todo.cpp).

<!-- example: docs/tutorials/code/03-todo.cpp -->
```cpp
// Tutorial 3: To-do list. Add, tick and remove tasks.
#include <memory>
#include <string>
#include <vector>

#include <uikit/uikit.hpp>

using namespace uikit;

// A task: its text and whether it is done. A "struct" groups data that belongs together.
struct Task {
    std::string text;
    bool done = false;
};

// Counts how many tasks are left and writes the footer sentence.
std::string pendingText(const std::vector<Task>& tasks) {
    int pending = 0;
    for (const Task& t : tasks)  // loop "for each task t"
        if (!t.done) ++pending;
    return std::to_string(pending) + " pending";
}

int main() {
    App app("tutorial-todo", "es.example.TutorialTodo");
    auto& window = app.createWindow({.title = "To-do", .width = 380, .height = 440});

    // The STATE: a list (std::vector) of tasks. Two examples so we do not start empty.
    // shared_ptr: the list lives as long as any callback uses it (so closing is safe).
    auto tasks = std::make_shared<std::vector<Task>>(std::vector<Task>{{"Learn uikit", true}, {"Build my first app", false}});

    // The column of tasks, empty for now; the rebuild() function will fill it.
    auto column = VStack({}).spacing(4);
    auto input = TextField("New task");
    auto status = Label("").secondary().verbatim();

    // rebuild deletes the rows and creates them again from the list. It is the simplest way: "redraw from the data".
    auto rebuild = [tasks, column, status]() mutable {
        column.clear();  // remove all the old rows
        for (std::size_t i = 0; i < tasks->size(); ++i) {  // a loop: repeat for every task
            // One checkbox per task. When ticked, we save the change in the list and update the footer.
            column.add(Checkbox((*tasks)[i].text, (*tasks)[i].done).onChange([tasks, status, i](bool on) mutable {
                (*tasks)[i].done = on;
                status.setText(pendingText(*tasks));
            }));
        }
        status.setText(pendingText(*tasks));
    };

    // Add: take the text, if it is not empty add it, clear the box and redraw.
    auto add = [tasks, input, rebuild]() mutable {
        if (input.value().empty()) return;
        tasks->push_back({input.value(), false});
        input.setText("");
        rebuild();
    };
    input.onSubmit([add](const std::string&) mutable { add(); });  // pressing Enter also adds

    // Remove done: std::erase_if deletes from the list every task that meets the condition.
    auto clearDone = Button("Remove done").onClick([tasks, rebuild]() mutable {
        std::erase_if(*tasks, [](const Task& t) { return t.done; });
        rebuild();
    });

    rebuild();  // first drawing

    window.setContent(VStack({HStack({input, Button("Add").style(ButtonStyle::Prominent).onClick(add)}).spacing(8),
                              ScrollView(column).height(250), HStack({status, Spacer(), clearDone})})
                          .spacing(12)
                          .padding(20));
    return app.run();
}
```

## 4. What it does, step by step

### Data comes first

The app has **one single place where the data lives**: `tasks`, a `std::vector<Task>`. Each `Task` has a `text` and a
`done`. The screen is just a reflection. This separation is the key to well-made apps: first the data, then "what is
seen" according to the data.

`std::make_shared<...>(...)` creates that list inside a `shared_ptr`. Why? Because the buttons' callbacks run **later**,
and they want to keep the list even if the function that created it is gone. Each lambda keeps a copy of the `shared_ptr`
(that is why `tasks` appears in the captures `[tasks, ...]`), and the list lives until the last copy dies. You reach it
with `(*tasks)[i]` or `tasks->push_back(...)`: the arrow `->` means "go to what it points to".

### `rebuild`: redraw from the data

```cpp
column.clear();
for (std::size_t i = 0; i < tasks->size(); ++i) { ... column.add(Checkbox(...)); }
```

`column` is an empty `VStack`. `rebuild` empties it (`clear`) and, with a `for` loop<!--[[loop|loop]]-->, adds (`add`) one checkbox per
task. The loop says: start with `i = 0`; while `i` is less than the number of tasks, do what is inside and then add 1 to
`i`. So `i` is 0, 1, 2... once per task.

Is deleting and recreating efficient? For a to-do list, more than enough. It is the simplest technique and the hardest
to get wrong: after every change the screen is rebuilt **entirely** from the data, so it never gets out of sync.

### Ticking a task

Each `Checkbox` gets a callback (`onChange`) that receives a `bool` (`on`: ticked or not). We save that value in
`(*tasks)[i].done` and update the footer count with `pendingText`. Note that here we do **not** call `rebuild`, because
we would be destroying the checkbox right while uikit is running its own callback, which is risky. When only one value
changes, updating that value is enough.

### Adding and removing

* `add` takes what was typed (`input.value()`), if it is not empty (if<!--[[if-else|if]]-->) appends it to the list
  (`push_back`), clears the box (`setText("")`) and calls `rebuild`. It is used in two places: the **Add** button and
  `input.onSubmit(...)`, which runs when you press Enter inside the box.
* **Remove done** uses `std::erase_if`, which deletes from the list every element for which the condition is true. The
  condition is another lambda: `[](const Task& t) { return t.done; }`.

### The ScrollView

`ScrollView(column).height(250)` puts the column in a porthole 250 points tall. If there are more tasks than fit,
scrollbars appear and you can scroll with the wheel or the trackpad.

```
Window
└── VStack
    ├── HStack: TextField + Button Add
    ├── ScrollView
    │   └── VStack (column)
    │       ├── Checkbox "Learn uikit"
    │       └── Checkbox "Build my first app"
    └── HStack: Label "1 pending" + Spacer + Button Remove done
```

(`Spacer()` is an elastic gap that pushes the button to the right.)

## 5. Build and run

Same as the previous tutorial: a folder with `main.cpp` (this code) and this `CMakeLists.txt`:

```cmake
cmake_minimum_required(VERSION 3.21)
project(todo CXX)
find_package(uikit REQUIRED)
add_executable(todo main.cpp)
target_link_libraries(todo PRIVATE uikit::uikit)
```

```sh
cmake -S . -B build -G Ninja && cmake --build build && ./build/todo
```

From the repository: `./build/tutorials/tutorial-03-todo` (after `cmake -S docs/tutorials -B build/tutorials -G Ninja && cmake --build build/tutorials`).

## 6. What you will see

Two example tasks ("Learn uikit" already ticked and "Build my first app"), "1 pending" at the bottom left and the
**Remove done** button on the right. Type something and press Enter: a new task appears and the count goes up. Tick a box:
the count goes down. Press **Remove done**: the ticked ones disappear.

## 7. Try changing...

1. A **Clear all** button that deletes everything: in the last `HStack`, before `clearDone`, add
   `Button("Clear all").onClick([tasks, rebuild]() mutable { tasks->clear(); rebuild(); })`.
2. Change the text of the starting tasks, or leave them empty (`std::vector<Task>{}`).
3. Change `.height(250)` to `.height(120)` and add 6 tasks: you will see the scrolling.
4. Change `"New task"` (the hint text, or *placeholder*, of the field) to whatever you like.

## 8. If something fails

* **Pressing Add does nothing**: the box is empty (the program ignores that on purpose).
* **`no match for call to ... lambda`**: `mutable` is missing on a lambda that modifies something captured; see
  [tutorial 2](02-counter.md#8-if-something-fails).
* **Segmentation fault when closing or pressing**: almost always data that no longer exists. That is why the list is a
  `shared_ptr`. If you keep it in a normal variable and capture it with `&`, it may stop existing before the callback.
* **The list does not update**: did you change `tasks` but not call `rebuild()`?

## 9. What you have learned

* Keep the data in one place (a `std::vector`) and let the screen reflect it.
* A `for` loop walks a list; `rebuild` redoes the rows from the data.
* A `shared_ptr` keeps data alive while there are callbacks that need it.

[Index](../README.md) | Previous: [Tutorial 2](02-counter.md) | Next: [Tutorial 4: Unit converter](04-unit-converter.md)
