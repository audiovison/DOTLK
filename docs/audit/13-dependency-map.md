# DOTLK Audit 13 — Dependency Map

- **Status:** Complete map for planning (Master Directive §17.13).

## 1. Milestone dependency graph

```text
M00 foundation ─▶ M01 spec freeze ─▶ M02 lexer/parser ─▶ M03 AST+diagnostics
                                                              │
        M04 semantic ─▶ M05 types ──┬─────────────────────────┤
                                    ▼                         ▼
                              M08 ownership            M06 LLVM ─▶ M07 native exe
                                    │                         │
                                    ▼                         ▼
                              M09 runtime ───────────▶ M10 stdlib core
                                    │                         │
                    M12 concurrency │        M11 generics ◀───┘
                                    ▼                         │
                              M13 FFI ◀───────────────────────┘
                                                              │
        M14 pkg manager (needs M07+M10) ─▶ M15 LSP/IDE ─▶ M16 debugger
                                                              │
        M17 Win/Linux hardening ─▶ M18 security/perf ─▶ M19 multimedia
                                                              │
                              M20 production QA ─▶ M21 DOTLK 1.0
```

Strict chain M00→M07 (audit 08). After M07, M08–M13 may overlap as
workstreams; M14+ are ecosystem-gated on M07+M10 evidence.

## 2. Module dependencies (build-level, arrows = “depends on”)

```text
dotlk (executable) ─▶ dotlk_lexer ─▶ dotlk_diagnostics (header-only)
                  └▶ dotlk_codegen (interface; LLVM only if enabled)
dotlk_tests ─▶ dotlk_lexer + catch2_amalgamated (test-only)
future: parser ─▶ lexer+diagnostics · semantic ─▶ ast
        types ─▶ semantic · hir/mir ─▶ types (+ ownership annotations)
        codegen ─▶ mir + LLVM · runtime ─▶ (platform) · std ─▶ runtime ABI
        tools/* ─▶ driver public APIs + diagnostics datatype
```

Enforced by CMake target links (audit 02 §2): nothing in the frontend
list may link `dotlk_codegen`/LLVM.

## 3. External dependencies (pinned)

| Dependency | Version / policy | Where | Licence |
| --- | --- | --- | --- |
| C++ compiler | C++20: GCC ≥13, Clang ≥16, MSVC ≥19.38 (VS2022) — CI images pin specifics | build | project toolchain terms |
| CMake | ≥3.28 (presets v3) | build | BSD-3-Clause (tool) |
| Ninja | preset default generator (contributors/CI); Make/VS also supported | build | MIT (tool) |
| Catch2 | **v3.7.1 amalgamated, vendored** `third_party/catch2/` (+ licence file) | tests only | BSL-1.0 |
| LLVM | **Pin chosen at M06 kickoff** per release line; prebuilt only, never built in CI | codegen (M06+) | Apache-2.0 WITH LLVM-exception |
| clang-format / clang-tidy | CI-installed (format job blocking, tidy report-only at M00) | quality | Apache-2.0 (tool) |
| GitHub Actions | hosted runners, actions/checkout@v4 etc. | CI | — |

No other third-party code is linked at M00. Any addition needs a
licence review (dept 18) + a row in this table + NOTICE entries at
release time (M21).

## 4. DOTLK-on-DOTLK bootstrap note

When the stdlib (M10) is written in DOTLK itself, `std` becomes a
self-hosting dependency: the compiler must compile its own library
before M10 can be called done. Plan the bootstrap test (compiler
builds stdlib, stdlib test programme runs) inside M10's acceptance —
it is the cheapest possible “the language works” proof.
