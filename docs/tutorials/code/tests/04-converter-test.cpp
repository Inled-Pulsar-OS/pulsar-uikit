// Unit test of the pure functions of tutorial 4 (no window is opened). Built and run by check.sh.
#define CONVERTER_NO_MAIN
#include "../04-converter.cpp"

#include <cmath>
#include <cstdio>

static int failures = 0;
#define CHECK(cond)                                                    \
    do {                                                               \
        if (!(cond)) { std::printf("FAIL: %s\n", #cond); ++failures; } \
    } while (0)

int main() {
    CHECK(!parseNumber(""));
    CHECK(!parseNumber("abc"));
    CHECK(!parseNumber("12abc"));
    CHECK(parseNumber("12.5") == 12.5);
    CHECK(parseNumber("-3") == -3.0);
    CHECK(std::fabs(convert(0, 10) - 6.21371) < 1e-9);
    CHECK(std::fabs(convert(1, 1) - 2.204623) < 1e-9);
    CHECK(convert(2, 100) == 212.0);
    CHECK(convert(2, 0) == 32.0);
    CHECK(describe(0, "10") == "10.00 km = 6.21 mi");
    CHECK(describe(0, "") == "Type a number");
    CHECK(describe(1, "x") == "That is not a number");
    if (!failures) std::puts("converter logic ok");
    return failures ? 1 : 0;
}
