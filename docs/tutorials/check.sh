#!/usr/bin/env bash
# Makes sure the learning path (docs/es, docs/en, docs/tutorials) is true:
#   1. every code block marked `<!-- example: PATH -->` in the pages is identical to that file (embed.py, which also
#      picks the //es: / //en: comments by page language);
#   2. every C++ tutorial program builds (cmake) and starts: it renders a few frames in a private headless session
#      (Xvfb + its own D-Bus + fake HOME, tests/isolated-session.sh; nothing opens on your desktop) and saves a PNG;
#   3. the Python and Rust tutorial programs do the same, when python3 / cargo are present;
#   4. the glossary check passes (tools/docs_glossary.py check).
#   docs/tutorials/check.sh [outdir] [--save-images]     (default outdir: ./build/tutorials-check)
# --save-images copies the screenshots to docs/images/tutorials/<name>.png (the pages use those).
# Python and Rust need libuikit_c: installed, or from a build tree (see docs/bindings/check.sh):
#   UIKIT_C_LIB_DIR=<build>/src/capi UIKIT_C_LIBRARY=<build>/src/capi/libuikit_c.so.1 LD_LIBRARY_PATH=<build>/src/capi:<build>/src
# Needs: cmake, ninja, a C++20 compiler, Xvfb, dbus-run-session and an installed pulsar-uikit; python3, cargo optional.
set -euo pipefail
here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
root="$(cd "$here/../.." && pwd)"
save=0; outarg=""
for a in "$@"; do case "$a" in --save-images) save=1;; *) outarg="$a";; esac; done
out="$(realpath -m "${outarg:-build/tutorials-check}")"
session="$root/tests/isolated-session.sh"
mkdir -p "$out"
fail=0

# ---- 1. the code in the pages is the code that runs -------------------------------------------------------------------------------
python3 -I "$here/embed.py" check || fail=1

run_example() { # name, command...
    local name="$1"; shift
    rm -f "$out/$name.png"
    if UIKIT_SCREENSHOT="$out/$name.png" UIKIT_SCREENSHOT_FRAMES=8 timeout 90 "$session" "$@" >"$out/$name.log" 2>&1 \
       && [ -s "$out/$name.png" ]; then
        echo "ok    $name"
        if [ "$save" = 1 ]; then cp "$out/$name.png" "$root/docs/images/tutorials/$name.png"; fi
    else echo "FAIL  $name (see $out/$name.log)"; fail=1; fi
}

# ---- 2. C++ ---------------------------------------------------------------------------------------------------------------------
cmake -S "$here" -B "$out/build" -G Ninja >/dev/null
cmake --build "$out/build"
for exe in "$out"/build/tutorial-*; do
    [ -x "$exe" ] || continue
    run_example "${exe##*/tutorial-}" "$exe"
done

# ---- 2b. the first-app project of the "first app" page: the CMakeLists.txt shown there, built from scratch ---------------------------
rm -rf "$out/first-app"; mkdir -p "$out/first-app"
cp "$here/first-app/CMakeLists.txt" "$out/first-app/CMakeLists.txt"
cp "$here/code/01-hello.cpp" "$out/first-app/main.cpp"
cmake -S "$out/first-app" -B "$out/first-app/build" -G Ninja >/dev/null
cmake --build "$out/first-app/build"
run_example "first-app" "$out/first-app/build/hello"

# The translations concept page (c09) is also shown in Spanish: same program, UIKIT_LANGUAGE=es (stock catalogue).
if [ -x "$out/build/tutorial-c09-i18n" ]; then
    run_example c09-i18n-es env UIKIT_LANGUAGE=es "$out/build/tutorial-c09-i18n"
fi

if [ -x "$out/build/test-04-converter" ]; then
    if "$out/build/test-04-converter"; then echo "ok    test-04-converter (pure functions of tutorial 4)"; else echo "FAIL  test-04-converter"; fail=1; fi
fi

# ---- 3. Python and Rust -----------------------------------------------------------------------------------------------------------
# They need libuikit_c (the C layer the bindings load). With the package not installed (or an older one without it) they are
# skipped, never faked; point UIKIT_C_LIB_DIR / UIKIT_C_LIBRARY / LD_LIBRARY_PATH at a build tree to run them.
if [ -n "${UIKIT_C_LIB_DIR:-}${UIKIT_C_LIBRARY:-}" ] || pkg-config --exists uikit-c 2>/dev/null; then
    for src in "$here"/code/python/*.py; do
        [ -e "$src" ] || continue
        name="$(basename "$src" .py)"
        run_example "python-$name" env PYTHONPATH="$root/bindings/python" python3 "$src"
    done
    if command -v cargo >/dev/null && [ -f "$here/code/rust/Cargo.toml" ]; then
        export CARGO_TARGET_DIR="${CARGO_TARGET_DIR:-$out/cargo-target}"
        ( cd "$here/code/rust" && cargo build --offline --bins -q )
        for src in "$here"/code/rust/src/bin/*.rs; do
            [ -e "$src" ] || continue
            name="$(basename "$src" .rs)"
            run_example "rust-$name" "$CARGO_TARGET_DIR/debug/$name"
        done
    else
        echo "skip  rust (cargo or docs/tutorials/code/rust missing)"
    fi
else
    echo "skip  python and rust (libuikit_c not found: install a pulsar-uikit that ships it, or set UIKIT_C_LIB_DIR)"
fi

# ---- 4. glossary ------------------------------------------------------------------------------------------------------------------
python3 -I "$root/tools/docs_glossary.py" check --glossary "$root/docs/glossary/terms.json" --docs-dir "$root/docs" || fail=1
exit $fail
