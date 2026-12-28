# DOTLK

### Build Anything. Run Everywhere.

**DOTLK** is an independent, modern, compiled, high-performance,
general-purpose programming language — native performance in the
spirit of C++, with a modern syntax, explicit memory control, and
safety by default where it costs nothing. DOTLK has its **own**
language specification, frontend, HIR/MIR, and type/memory rules;
LLVM is used only as the code-generation backend from milestone M06.

> Repository (proposed): `github.com/dotsoftwarelk/DOTLK` — creation
> is pending owner `gh auth login` + push (see
> `docs/audit/15-implementation-backlog.md` §4). Until that push, CI
> below is *configured and locally verified*, not yet run on GitHub.

## Status — honest, per milestone

| Milestone | State |
| --- | --- |
| M00 Project foundation | ✅ **this repo** — CMake/C++20 skeleton, lexer prototype, Catch2/CTest green, specs + audit set, CI configured |
| M01 Language specification | 📄 drafts in `docs/specification/` (freeze pending review) |
| M02 Lexer & Parser | 🔜 lexer prototype done; parser is the next gate |
| M03–M05 AST, semantics, types | ⏳ planned (`compiler/{ast,semantic,types}` reserved) |
| M06–M07 LLVM + native executables | ⏳ planned (`DOTLK_WITH_LLVM` OFF by default today) |
| M08–M21 | ⏳ planned — see roadmap below |

Nothing is claimed executable beyond the lexer: `dotlk check` today
performs a **lexical** check and says so. `dotlk build` reports its
M06/M07 milestone instead of faking a binary. That honesty is a
project rule, not a limitation to hide.

## Quick start (verified)

Prerequisites: C++20 compiler (GCC ≥13 / Clang ≥16 / MSVC ≥19.38),
CMake ≥3.28, Git. Ninja optional (presets use it; plain CMake works).

```bash
# Linux/macOS (Make or Ninja)
cmake -S . -B build/m00 -DCMAKE_BUILD_TYPE=Debug
cmake --build build/m00
ctest --test-dir build/m00 --output-on-failure
./build/m00/dotlk check examples/hello.dotlk
./build/m00/dotlk --version
```

```powershell
# Windows (Visual Studio 2022 generator)
cmake -S . -B build -A x64
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\dotlk.exe check examples\hello.dotlk
```

Or with presets (needs Ninja): `cmake --preset linux-x64-debug`,
`cmake --build --preset linux-x64-debug`, `ctest --preset linux-x64-debug`.
Linux one-liner: `./scripts/build-linux.sh`.

Try it:

```bash
./build/m00/dotlk new myapp
./build/m00/dotlk check myapp/main.dotlk
printf 'module broken;\nfn main() -> i32 {\n let s = "oops;\n}' > broken.dotlk
./build/m00/dotlk check broken.dotlk   # span-accurate diagnostic, exit 1
```

## The language (draft — not executable yet beyond lexing)

```rust
module hello;

fn main() -> i32 {
    let message: string = "Hello from DOTLK!";
    print(message);
    return 0;
}
```

Design: static + strong typing, type inference where local,
`let`/`var`/`const`, `struct`/`trait`/`enum`, compile-time generics,
ownership + borrowing + lifetimes with explicit `unsafe`, no
mandatory GC, `Result`/`Option` errors, threads/tasks/channels,
native modules, C-ABI FFI. Full drafts:
[`docs/specification/`](docs/specification/) —
LANGUAGE_SPEC · SYNTAX_SPEC · TYPE_SYSTEM · MEMORY_MODEL · ABI_SPEC ·
ERROR_HANDLING · MODULE_SYSTEM · COMPATIBILITY_POLICY.

## CLI status

| Command | Today | Arrives |
| --- | --- | --- |
| `dotlk check <f.dotlk>` | ✅ lexical check | parser-aware in M02 |
| `dotlk new <name>` | ✅ scaffolds `dotlk.toml` + `main.dotlk` | templates grow M14 |
| `dotlk build` / `run` | ⚠️ reports M06/M07 | M06/M07 |
| `dotlk test` / `add` | ⚠️ reports M14+ | M14 |
| `dotlk fmt` / `doc` | ⚠️ reports M15 | M15 |
| `dotlk debug` | ⚠️ reports M16 | M16 |

## Repository layout

```text
DOTLK/
├── CMakeLists.txt / CMakePresets.json   # C++20 build (Ninja/Make/VS)
├── compiler/
│   ├── diagnostics/   # ✅ span diagnostics (shared by all stages)
│   ├── lexer/         # ✅ lexer prototype + tokens
│   ├── driver/        # ✅ dotlk CLI skeleton (main.cpp)
│   ├── codegen/       # LLVM boundary stub (M06) — only LLVM client allowed
│   └── parser/ ast/ semantic/ types/ hir/ mir/   # owned placeholders
├── runtime/           # memory/concurrency/platform/abi (M08+ placeholders)
├── std/               # core/memory/collections/strings/math/io/... (M10+)
├── tools/             # dotlk (packaging), formatter, lsp, debugger, package-manager
├── tests/             # lexer+diagnostics real (Catch2); rest reserved w/ owners
├── third_party/catch2/  # vendored Catch2 v3.7.1 amalgamated (BSL-1.0, tests only)
├── benchmarks/ examples/ scripts/
├── docs/
│   ├── audit/15 reports   # 01-repository-audit … 15-implementation-backlog
│   ├── specification/     # 8 spec drafts
│   ├── architecture/      # ADR-0001…0004
│   └── tutorials/
├── .github/workflows/     # CI: build-test (Win+Linux), format, clang-tidy
└── README.md LICENSE CONTRIBUTING.md SECURITY.md CHANGELOG.md
```

## Roadmap (M00–M21, gated — no date promises)

M00 foundation ✅ → M01 spec freeze → M02 lexer/parser → M03 AST →
M04 semantics → M05 types → M06 LLVM → M07 native executables
(**Compiler Alpha**) → M08 ownership → M09 runtime → M10 stdlib core
→ M11 generics → M12 concurrency → M13 FFI (**Systems Beta**) →
M14 packages → M15 LSP/IDE → M16 debugger → M17 Win/Linux hardening
→ M18 security/perf → M19 multimedia → M20 production QA →
M21 **DOTLK 1.0**. Details + acceptance gates:
[`docs/audit/08-m00-m21-roadmap.md`](docs/audit/08-m00-m21-roadmap.md).
Post-1.0 programmes (DOTLK Audio/Game/OS/Graphics/Studio/Compute)
are built *in* DOTLK afterwards — they are not 1.0 deliverables.

## Engineering principles

- **Own the frontend:** lexer→MIR is DOTLK's; LLVM starts at codegen
  (ADR-0003). DOTLK is not a C++ wrapper or a renamed language.
- **Small working compiler first:** generics/concurrency/ecosystem
  only after M07 produces real native binaries.
- **Evidence over claims:** every milestone gate needs executed
  tests; docs never describe unimplemented features as done.
- **No fake success:** unimplemented commands name their milestone.
- **Free-tier friendly:** GitHub-hosted CI, prebuilt LLVM (later),
  vendored test framework — no mandatory paid dependencies.

## Contributing · Security · License

See [CONTRIBUTING.md](CONTRIBUTING.md) (branches, PR evidence rules,
one-owner-per-file) and [SECURITY.md](SECURITY.md) (report privately;
never commit credentials — a leaked token is revoked first, always).
License: **MIT** (proposed/applied; third-party notices in LICENSE —
Catch2 BSL-1.0 vendored for tests, LLVM notice before any
LLVM-linked distribution at M06+).

```text
DOTLK — Build Anything. Run Everywhere.
```
