# Hello from DOTLK (M00 tutorial — honest edition)

What you can actually do today, and what is still on the roadmap.
Every command below was verified in the M00 delivery environment.

## 1. Build the skeleton compiler

Requirements: a C++20 compiler (GCC ≥13 / Clang ≥16 / MSVC ≥19.38),
CMake ≥3.28, Git. Ninja is used by the presets; without it, plain
CMake commands work too.

```bash
cmake -S . -B build/m00 -DCMAKE_BUILD_TYPE=Debug
cmake --build build/m00
ctest --test-dir build/m00 --output-on-failure
```

Expected: Catch2 suites pass (lexer + diagnostics), and the
`dotlk-check-hello` / `dotlk-check-vector2` CTests pass.

## 2. Lex-check the hello example

```bash
./build/m00/dotlk check examples/hello.dotlk
# ok: examples/hello.dotlk lexical check passed (26 tokens; parser arrives in M02)

./build/m00/dotlk check examples/vector2.dotlk
# ok: ... (61 tokens; parser arrives in M02)
```

Break a string literal and you get a span-accurate diagnostic with a
hint — try removing the closing quote in a copy of the file. Note the
wording: **lexical** check. Parsing (M02), type checking (M05) and
native execution (M07) do not exist yet, and `dotlk build` will tell
you exactly that instead of pretending.

## 3. Scaffold a project

```bash
./build/m00/dotlk new myapp
./build/m00/dotlk check myapp/main.dotlk
```

Creates `myapp/dotlk.toml`, `myapp/main.dotlk`, `myapp/README.md`.

## 4. Where this goes next

M01 freezes the specification in `docs/specification/` → M02 teaches
`dotlk check` to *parse* (module/fn/struct statements) → … → M07
produces the first native executable. The roadmap with gates is
`docs/audit/08-m00-m21-roadmap.md`.
