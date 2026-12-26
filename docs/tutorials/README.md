# Maintaining the learning path

The beginner documentation lives in `docs/es/` (Spanish) and `docs/en/` (English) with the same structure; the
programs it shows live here, in `docs/tutorials/code/`. Three tools keep it honest, and `check.sh` runs them all.

| Tool | What it does |
|---|---|
| `embed.py sync` / `check` | pastes the programs into the pages (`<!-- example: docs/tutorials/code/02-counter.cpp -->` followed by an empty fence) and fails when a page differs from the file. Comments tagged `//es:` / `//en:` (`#es:` / `#en:`) are shown only in that language. |
| `check.sh [outdir] [--save-images]` | builds every C++ program (`CMakeLists.txt` here, one executable per `code/*.cpp`), runs it a few frames in a private headless session (`tests/isolated-session.sh`: Xvfb + own D-Bus + fake HOME), saves a PNG, also for `code/python/*.py` and the Rust crate in `code/rust/`, then runs the glossary check. `--save-images` copies the PNGs to `docs/images/tutorials/`. |
| `../../tools/docs_glossary.py` | `[[term]]` marks in the pages become links that open Google AI Mode with a beginner prompt; builds `docs/es/glosario.md` and `docs/en/glossary.md` from `docs/glossary/terms.json`; checks marks, orphans and URL encoding. |

## Writing a page

* Marks: `[[callback]]` or `[[callback|callbacks]]` (shown text). The first use per page becomes a link, the rest plain
  text. Run `tools/docs_glossary.py expand --glossary docs/glossary/terms.json --docs-dir docs` after editing; never
  edit an expanded link by hand. A new word goes into `terms.json` (both languages), then `generate`.
* Code: write it in `code/`, embed it with the marker above, run `embed.py sync`. Every program must start, render and
  work without arguments in the headless session (no file, no network).
* Screenshots: `docs/images/tutorials/<program name>.png`, produced by `check.sh --save-images`; never hand-made.
* Pages in `es/` and `en/` have the same file structure; a change to one is made to the other.
