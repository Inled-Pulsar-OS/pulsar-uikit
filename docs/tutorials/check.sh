#!/usr/bin/env bash
# Makes sure the learning path (docs/es, docs/en, docs/tutorials) is true:
#   1. every code block marked `<!-- example: PATH -->` in the pages is identical to that file;
#   2. every C++ tutorial program builds (cmake) and starts: it renders a few frames in a private headless session
#      (Xvfb + its own D-Bus + fake HOME, tests/isolated-session.sh; nothing opens on your desktop) and saves a PNG;
#   3. the Python and Rust tutorial programs do the same, when python3 / cargo are present;
#   4. the glossary check passes (tools/docs_glossary.py check).
#   docs/tutorials/check.sh [outdir] [--save-images]     (default outdir: ./build/tutorials-check)
# --save-images copies the screenshots to docs/images/tutorials/<name>.png (the pages use those).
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
python3 -I - "$root" <<'PY' || fail=1
import re, sys, pathlib
root = pathlib.Path(sys.argv[1]); bad = 0; n = 0
for page in sorted((root / "docs").glob("*/**/*.md")) + sorted((root / "docs").glob("*/*.md")):
    for m in re.finditer(r"<!-- example: (\S+) -->\n```\w*\n(.*?)\n```", page.read_text(), re.S):
        n += 1
        f = root / m.group(1)
        if not f.exists():
            print(f"FAIL  {page.relative_to(root)}: {m.group(1)} does not exist"); bad = 1
        elif m.group(2) != f.read_text().rstrip("\n"):
            print(f"FAIL  {page.relative_to(root)}: block for {m.group(1)} differs from the file"); bad = 1
print(f"ok    {n} code blocks in the pages match their files" if not bad else "")
sys.exit(bad)
PY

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

# ---- 3. Python and Rust -----------------------------------------------------------------------------------------------------------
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

# ---- 4. glossary ------------------------------------------------------------------------------------------------------------------
python3 -I "$root/tools/docs_glossary.py" check --glossary "$root/docs/glossary/terms.json" --docs-dir "$root/docs" || fail=1
exit $fail
