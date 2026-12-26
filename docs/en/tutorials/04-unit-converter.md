# Tutorial 4: Unit converter

**What you will get:** an app where you type a number, choose a conversion (km to miles, kg to pounds, Celsius to
Fahrenheit) and see the result instantly. You will learn to **read what the user types without the program breaking**.

![The converter: 10.00 km = 6.21 mi](../../images/tutorials/04-converter.png)

## 1. Goal

A selector with three options, a text box with a number and a result line that updates **while you type**.

## 2. New concepts

* A [segmented control (SegmentedControl)](https://www.google.com/search?udm=50&q=I%27m%20learning%20to%20build%20desktop%20apps%20with%20uikit%2C%20a%20C%2B%2B%20GUI%20library.%20Explain%20like%20I%27m%20a%20beginner%20what%20%22SegmentedControl%22%20is%20in%20a%20graphical%20interface%2C%20with%20an%20analogy%20and%20a%20very%20simple%20C%2B%2B%20example. "Explain it with Google's AI (AI Mode)")<!--[[segmented-control|segmented control (SegmentedControl)]]--> is a row of joined options where only one is chosen (like
  the small tabs of iOS or macOS).
* A [text (std::string)](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22string%22%20mean%20in%20C%2B%2B%3F%20Explain%20it%20step%20by%20step%2C%20with%20a%20real-life%20analogy%20and%20a%20short%20code%20example. "Explain it with Google's AI (AI Mode)")<!--[[string|text (std::string)]]--> is a chain of letters. What the user types always arrives as **text**, even if it is digits:
  `"12"` is not the number 12 until you convert it.
* [Turning text into a number](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20parsing%20%28turning%20a%20text%20into%20a%20number%29%20is%20in%20C%2B%2B%20and%20how%20to%20check%20for%20errors%20when%20the%20text%20is%20not%20valid%2C%20with%20a%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[parsing|Turning text into a number]]--> (*parsing*) is that conversion. It can fail: `"hello"` is not a number.
* An [exception](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20an%20exception%20is%20in%20programming%20%28try%2Fcatch%29%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example%20in%20C%2B%2B%20and%20Python. "Explain it with Google's AI (AI Mode)")<!--[[exception|exception]]--> is the error notice a function throws when it cannot do its job; with `try`/`catch` we catch it
  instead of letting the program crash.
* `std::optional` is a box that can hold a value **or be empty**. Perfect for "a number, or nothing if the text was not
  valid".
* A [unit test](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22unit%20test%22%20mean%3F%20Explain%20it%20in%20plain%20words%2C%20with%20an%20analogy%20and%20a%20short%20example. "Explain it with Google's AI (AI Mode)")<!--[[unit-test|unit test]]--> is a small program that checks that a function gives the right answers.
* A [switch](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20beginner%20what%20the%20switch%2Fcase%20statement%20is%20in%20C%2B%2B%2C%20with%20a%20very%20simple%20example%20and%20when%20to%20use%20it%20instead%20of%20if%2Felse. "Explain it with Google's AI (AI Mode)")<!--[[switch-case|switch]]--> chooses between several cases according to a value.

## 3. The complete code

The file is [`docs/tutorials/code/04-converter.cpp`](../../tutorials/code/04-converter.cpp).

<!-- example: docs/tutorials/code/04-converter.cpp -->
```cpp
// Tutorial 4: Unit converter. Read a number and calculate.
#include <cstdio>
#include <optional>
#include <string>

#include <uikit/uikit.hpp>

using namespace uikit;

// --- Pure logic: normal functions, no windows. That way they can be tested alone. ---

// Turns text into a number. Returns "nothing" (nullopt) if the text is not a valid number.
std::optional<double> parseNumber(const std::string& text) {
    try {
        std::size_t used = 0;
        double v = std::stod(text, &used);  // stod throws an exception if there is no number
        if (used != text.size()) return std::nullopt;  // leftover letters: "12abc" is not valid
        return v;
    } catch (...) {
        return std::nullopt;  // empty or invalid text
    }
}

// Each conversion: index 0 = km<->miles, 1 = kg<->pounds, 2 = C<->F.
double convert(int kind, double value) {
    switch (kind) {
        case 0: return value * 0.621371;
        case 1: return value * 2.204623;
        default: return value * 9.0 / 5.0 + 32.0;
    }
}

const char* fromUnit(int kind) { return kind == 0 ? "km" : kind == 1 ? "kg" : "°C"; }
const char* toUnit(int kind) { return kind == 0 ? "mi" : kind == 1 ? "lb" : "°F"; }

// Prepares the sentence to show, or a friendly warning if the number is not valid.
std::string describe(int kind, const std::string& text) {
    if (text.empty()) return "Type a number";
    auto v = parseNumber(text);
    if (!v) return "That is not a number";
    char buf[64];
    std::snprintf(buf, sizeof buf, "%.2f %s = %.2f %s", *v, fromUnit(kind), convert(kind, *v), toUnit(kind));
    return buf;
}

#ifndef CONVERTER_NO_MAIN  // (a test can include this file without the window)
int main() {
    App app("tutorial-converter", "es.example.TutorialConverter");
    auto& window = app.createWindow({.title = "Converter", .width = 380, .height = 240});

    int kind = 0;  // which conversion is chosen
    auto input = TextField("Number").text("10");
    auto result = Label(describe(kind, "10")).font(TextStyle::Title2).verbatim();

    // When the number or the conversion changes, we recalculate and show the result.
    auto update = [&kind, input, result]() mutable { result.setText(describe(kind, input.value())); };
    input.onChange([update](const std::string&) mutable { update(); });
    auto choice = SegmentedControl({"km - mi", "kg - lb", "C - F"}, 0).onChange([&kind, update](int i) mutable {
        kind = i;
        update();
    });

    window.setContent(VStack({choice, input, result}).spacing(14).padding(24));
    return app.run();
}
#endif
```

## 4. What it does, step by step

### First, the logic without windows

Notice there is **nothing** from uikit in the functions `parseNumber`, `convert`, `describe`... They are normal functions
that receive data and return data. Writing them like this has a huge advantage: they can be **tested on their own**,
without opening any window. We do it below.

### `parseNumber`: reading without breaking

```cpp
double v = std::stod(text, &used);
```

`std::stod` ("string to double") turns text into a number with [decimal](https://www.google.com/search?udm=50&q=Explain%20to%20me%20like%20I%27m%20a%20complete%20beginner%20what%20%22floating-point%20number%22%20is%20in%20C%2B%2B%20programming%2C%20with%20an%20everyday%20analogy%20and%20a%20very%20simple%20example. "Explain it with Google's AI (AI Mode)")<!--[[float|decimal]]-->s (`double`). If the text does not start with a
number, it throws an exception<!--[[exception|exception]]-->; `try { ... } catch (...) { return std::nullopt; }` catches it and returns "nothing".
We also check `used != text.size()`: `stod` would read `"12abc"` as 12 and ignore `abc`; we want to reject it.

Whoever calls `parseNumber` gets a `std::optional<double>`: a number, or "empty". With `if (!v)` it asks "did it come back
empty?". With `*v` it takes the number out. **Golden rule:** the user's text can be anything; never assume it is valid.

### `convert` and the units

`convert(kind, value)` uses a `switch`: according to `kind` (0, 1 or 2) it multiplies by the miles factor, the pounds
factor or the Fahrenheit formula (`C * 9/5 + 32`). `fromUnit` and `toUnit` return the unit names.

### `describe`: the sentence, with tact

If the box is empty it says "Type a number"; if it is not a number it says "That is not a number" (instead of closing the
app or showing `nan`); if all is well, it formats with `snprintf`: `%.2f` means "number with 2 decimals".

### Connecting with the window

* `int kind = 0;` and `input` are the **state**: the chosen conversion and the text of the box.
* `update` recalculates and writes the result in the `Label`.
* `input.onChange(...)` calls `update` every time the text changes (letter by letter) and
  `SegmentedControl(...).onChange([&kind, update](int i) ...)` does it when you choose another option. `i` is the chosen
  position (0, 1 or 2).

### What `CONVERTER_NO_MAIN` is

The `#ifndef ... #endif` around `main` means that, if a test file defines `CONVERTER_NO_MAIN` first, the window part is
skipped and only the functions are used. It is a trick to be able to test them. For you, in the normal app, nothing changes.

**A word you will have seen:** `const` (in `const std::string& text`) means [constant](https://www.google.com/search?udm=50&q=I%27m%20new%20to%20programming.%20What%20does%20%22const%22%20mean%20in%20C%2B%2B%3F%20Explain%20it%20step%20by%20step%2C%20with%20a%20real-life%20analogy%20and%20a%20short%20code%20example. "Explain it with Google's AI (AI Mode)")<!--[[const|constant]]-->: it promises the function will not modify that data. It prevents mistakes and lets C++ avoid copying the whole text (the `&`).

## 5. Testing the logic (unit test)

[`docs/tutorials/code/tests/04-converter-test.cpp`](../../tutorials/code/tests/04-converter-test.cpp) is a program that
includes the tutorial without the window and checks the important cases: empty text, letters, `12abc`, decimals,
temperatures and the final sentence. `docs/tutorials/check.sh` builds and runs it; it must print `converter logic ok`.
When you change the formulas someday, that test will warn you if you break something.

## 6. Build and run

`main.cpp` with the code and this `CMakeLists.txt`:

```cmake
cmake_minimum_required(VERSION 3.21)
project(converter CXX)
find_package(uikit REQUIRED)
add_executable(converter main.cpp)
target_link_libraries(converter PRIVATE uikit::uikit)
```

```sh
cmake -S . -B build -G Ninja && cmake --build build && ./build/converter
```

From the repository: `./build/tutorials/tutorial-04-converter` after building `docs/tutorials` as in tutorial 1.

## 7. What you will see

The selector with "km - mi" chosen, the box with `10` and below it `10.00 km = 6.21 mi`. Type `100` and switch to
"C - F": `100.00 °C = 212.00 °F`. Type `hello`: "That is not a number".

## 8. Try changing...

1. Reject negative numbers for km and kg: in `describe`, right after `if (!v) return "That is not a number";` add
   `if (*v < 0 && kind != 2) return "Use a positive number";`.
2. Change the `%.2f` format to `%.0f` to drop the decimals.
3. Add another conversion: a `case 3` in `convert` (metres to feet: `value * 3.28084`), names in `fromUnit`/`toUnit` and a
   fourth option `"m - ft"` in the `SegmentedControl`. Think how you would add a case to the test.
4. Put `.text("")` on the field so it starts empty.

## 9. If something fails

* **`terminate called after throwing an instance of 'std::invalid_argument'` (the program crashes)**: you called `std::stod` or
  `std::stoi` without `try/catch` on invalid text. That is what `parseNumber` is for.
* **The result looks odd with a comma or a dot**: this converter uses a decimal point (`12.5`), not a comma. Try `12.5`.
* **`optional` error**: do not use `*v` without first checking there is a value.
* **The result does not change when you choose another option**: did you forget to call `update()` in the
  `SegmentedControl` callback?

## 10. What you have learned

* The user's text must be validated; `optional` and `try/catch` help with that.
* Separating the logic (pure functions) from the window lets you test it alone.
* Each event (`onChange`) recalculates and updates: the same pattern as the counter.

[Index](../README.md) | Previous: [Tutorial 3](03-todo-list.md) | Next: [Tutorial 5: Settings](05-settings.md)
