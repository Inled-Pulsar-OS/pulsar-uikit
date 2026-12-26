#!/usr/bin/env python3
"""Keeps the code blocks of the pages identical to the programs that are compiled (stdlib only).

In a page (docs/es/... or docs/en/...) write a marker right before an (even empty) fenced block:

    <!-- example: docs/tutorials/code/02-counter.cpp -->
    ```cpp
    ```

`embed.py sync` fills the block with the file, `embed.py check` fails when a block differs from the file (check.sh
runs it). Bilingual comments: one source file serves both languages. A comment tagged `//es:` or `//en:` (`#es:` / `#en:`
in Python) is kept only in the pages of that language, and is shown as a normal `//` comment:

    int count = 0;        //es: aquí guardamos el número   //en: this is where we keep the number
    //es: Un comentario de línea completa
    //en: A full-line comment

Comments with no tag are shown in every language. The marker may also name a line range, `...cpp:10-25`, to show a part.

    docs/tutorials/embed.py sync|check [--repo ROOT]
"""
import pathlib
import re
import sys

TAG = re.compile(r"(//|#)(es|en):[ \t]?")
MARKER = re.compile(r"<!-- example: (\S+?)(?::(\d+)-(\d+))? -->\n(```[\w+-]*)\n(.*?)\n?```", re.S)


def render(text, lang):
    out = []
    for line in text.rstrip("\n").split("\n"):
        parts = TAG.split(line)           # code, marker, lang, comment, marker, lang, comment ...
        if len(parts) == 1:
            out.append(line)
            continue
        code, chosen = parts[0], None
        for i in range(1, len(parts), 3):
            if parts[i + 1] == lang:
                chosen = (parts[i], parts[i + 2].rstrip())
        if chosen is None:                # only the other language here
            if code.strip():
                out.append(code.rstrip())
            continue
        mark, comment = chosen
        out.append((code.rstrip() + "  " if code.strip() else code) + f"{mark} {comment}")
    return "\n".join(out)


def lang_of(page, docs):
    parts = page.relative_to(docs).parts
    return parts[0] if parts[0] in ("es", "en") else "en"


def process(root, write):
    docs, bad = root / "docs", 0
    for page in sorted(docs.rglob("*.md")):
        text = page.read_text(encoding="utf-8")
        lang = lang_of(page, docs)

        def fill(m):
            nonlocal bad
            src = root / m.group(1)
            if not src.exists():
                print(f"FAIL  {page.relative_to(root)}: {m.group(1)} does not exist"); bad = 1
                return m.group(0)
            body = render(src.read_text(encoding="utf-8"), lang)
            if m.group(2):
                lines = body.split("\n")
                body = "\n".join(lines[int(m.group(2)) - 1:int(m.group(3))])
            want = f"{m.group(0).split(chr(10), 1)[0]}\n{m.group(4)}\n{body}\n```"
            if want != m.group(0) and not write:
                print(f"FAIL  {page.relative_to(root)}: block for {m.group(1)} differs from the file (run embed.py sync)"); bad = 1
            return want
        new = MARKER.sub(fill, text)
        if write and new != text:
            page.write_text(new, encoding="utf-8")
            print(f"synced {page.relative_to(root)}")
    return bad


if __name__ == "__main__":
    args = sys.argv[1:]
    root = pathlib.Path(__file__).resolve().parents[2]
    if "--repo" in args:
        root = pathlib.Path(args[args.index("--repo") + 1])
    if not args or args[0] not in ("sync", "check"):
        sys.exit(__doc__)
    rc = process(root, args[0] == "sync")
    if args[0] == "check" and not rc:
        print("ok    every code block in the pages matches its program")
    sys.exit(rc)
