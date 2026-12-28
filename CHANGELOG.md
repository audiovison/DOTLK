# Changelog

Keep-a-Changelog format. DOTLK version tracks (spec / compiler /
runtime ABI / stdlib API) are versioned separately — see
`docs/specification/COMPATIBILITY_POLICY.md`.

## [Unreleased]

### Added — M00 Project Foundation (this delivery)

- Repository audit + 15 audit deliverables (`docs/audit/`), 8 draft
  specification documents (`docs/specification/`), ADR-0001…0004.
- CMake (≥3.28) C++20 build: lexer prototype, diagnostics library,
  `dotlk` driver skeleton (`--version`, `check`, `new`, honest
  milestone stubs for build/run/test/fmt/add/doc/debug), LLVM
  boundary stub (`DOTLK_WITH_LLVM` OFF by default).
- Catch2 v3.7.1 vendored amalgamated test framework + CTest wiring;
  lexer & diagnostics suites (60 assertions), driver smoke tests
  (`--version`, `check` on both examples) — all green locally.
- Examples: `hello.dotlk`, `vector2.dotlk` (lex-checked; parsing is M02).
- CI skeleton: GitHub Actions build-test matrix (Windows+Linux),
  clang-format check, clang-tidy (report-only at M00), PR/issue
  templates, branch/label governance docs.

### Known limitations (by design)

- No parser yet: `dotlk check` is lexical only; `build`/`run` need
  M06/M07 (LLVM). Syntax is a pre-freeze draft (M01 gate).
- GitHub repository not yet created/pushed (owner `gh auth login`
  step, audit 15 §4); CI has not run on GitHub until that first push.
