# DOTLK Audit 02 — DOTLK Technical Architecture

- **Status:** Proposed architecture (M00/M01). Implemented subset:
  diagnostics + lexer prototype + driver + CMake/Catch2 build (this repo).

## 1. System view

```text
                         DOTLK SOURCE (.dotlk)
                                  │
   ┌────────────── FRONTEND (C++20, LLVM-free) ──────────────┐
   │ Lexer ──▶ Parser ──▶ AST ──▶ Semantic Analysis           │
   │                                   │                      │
   │                              Type Checker                │
   │                                   │                      │
   │                    Ownership / Lifetime Checker (M08)    │
   │                                   │                      │
   │                              HIR ──▶ MIR                 │
   └──────────────────────────────────┬───────────────────────┘
                                      │ DOTLK MIR only crosses
                                      ▼  this boundary
   ┌────────────── BACKEND (M06+, the ONLY LLVM client) ──────┐
   │ LLVM IR generation ──▶ LLVM optimisation ──▶ object/exe  │
   └──────────────────────────────────────────────────────────┘
                                      │
        RUNTIME (M09): allocators · arenas · tasks/channels ·
                       platform layer (Win/Linux/macOS/Android)
                                      │
        STANDARD LIBRARY (M10): core/std APIs over runtime ABI
                                      │
        TOOLS (M14–M16): dotlk driver · pkg mgr · formatter ·
                         LSP · debugger · profiler
```

## 2. Layering rules (enforceable, ADR-0003)

1. Frontend modules (`compiler/lexer|parser|ast|semantic|types|hir|mir`)
   must not include LLVM headers or types. The compiler is retargetable
   precisely because this boundary is clean.
2. Only `compiler/codegen` links LLVM, only when `DOTLK_WITH_LLVM=ON`
   finds the pinned version (CMake enforces this today).
3. Runtime (`runtime/`) is target-owned C++ + platform shims; the
   language stdlib (`std/`) sits on the runtime ABI, never directly on
   OS APIs except through `runtime/platform` / `std/system`.
4. Tools consume stable frontend/driver APIs (diagnostics are data),
   never parser internals.
5. Test-only dependency (Catch2) never leaks into shipped targets.

## 3. Blueprint tree ↔ M00 tree reconciliation

| Blueprint (§8) | M00 reality |
| --- | --- |
| `compiler/{lexer,parser,ast,semantic,types,hir,mir,codegen,driver}` | Lexer + diagnostics + driver + codegen-stub implemented; the rest exist as owned `.gitkeep` dirs with milestone+owner notes (no fake code) |
| `tools/dotlk/` | Binary target `dotlk` built from `compiler/driver/main.cpp`; `tools/dotlk/README.md` records the mapping and future packaging role |
| `std/{core,io,math,collections,system}` + §4.2 full list | All §4.2 subdirs created as owned placeholders (M08/M10/M19) |
| `tests/{lexer,parser,compile-pass,…}` | Lexer+diagnostics suites real (Catch2); others owned placeholders |
| *(not in blueprint tree)* `compiler/diagnostics/` | Added deliberately: Master Directive §5 lists Diagnostics as a module; every stage reports through it |

## 4. Build architecture

CMake ≥3.28, C++20 (extensions off), presets for Linux/Windows/macOS
(Ninja where the preset says so; the sandbox verification used
Unix Makefiles + g++ — same CMakeLists, generator is not load-bearing).
Warnings-as-errors on by default (MSVC `/W4 /WX`, GCC/Clang
`-Wall -Wextra -Wpedantic -Werror`). `compile_commands.json` exported
for clang-tidy/LSP tooling in CI.

## 5. Platform strategy

Tier 1 Windows x86-64 + Linux x86-64 (1.0 gate), Tier 2 macOS
ARM64/x86-64, Tier 3 Android ARM64 cross (COMPATIBILITY_POLICY §4).
Support is claimed per-platform only with CI evidence (audit 10).

## 6. Unresolved

LLVM pinned version (decided at M06 kickoff, audit 04 §4) · runtime
linking model static/dynamic per platform (M09/M17) · plugin-style
compiler extensibility (explicitly *not* in v1 — keep the compiler
closed and testable) · GUI/IDE beyond LSP (M15 scope).
