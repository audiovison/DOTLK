# DOTLK Audit 14 — M00 Acceptance Criteria (checklist vs evidence)

Blueprint §11 M00 items, each with its evidence in this delivery.
**M00 verdict: criteria met locally; the single GitHub-side item
(first CI run on GitHub) is pending repo creation — see the last row.**

| # | M00 criterion | Evidence | Status |
| --- | --- | --- | --- |
| 1 | GitHub repository audit | Audit 01 (workspace empty; GitHub API rate-limited from sandbox; org/repo availability unverified; prior token proven invalid, not reused) | ✅ audit done, caveat recorded |
| 2 | Project structure created | Blueprint §8 tree in repo; future modules as owned `.gitkeep` dirs; reconciliations in audit 02 §3 | ✅ |
| 3 | CMake build system configured | `CMakeLists.txt` (C++20, options, warnings) + `CMakePresets.json` (Linux/Win/macOS) | ✅ builds (audit 09 §4) |
| 4 | C++ compiler requirements documented | THIS table's toolchain row + audit 13 §3 (GCC≥13 / Clang≥16 / MSVC≥19.38, CMake≥3.28) + README prerequisites | ✅ |
| 5 | LLVM integration strategy documented | Audit 04 §4 (pin-per-release-line, codegen-only linking, prebuilt in CI, compat tests) + ADR-0003 | ✅ |
| 6 | Language design document created | `docs/specification/LANGUAGE_SPEC.md` + audit 03 | ✅ draft |
| 7 | Initial syntax specification created | `docs/specification/SYNTAX_SPEC.md` (lexical rules match the implemented lexer) | ✅ draft |
| 8 | Architecture decision records created | `docs/architecture/adr-0001…0004` | ✅ |
| 9 | Department ownership assigned | Audit 07 (21 departments, one owner per file rule) | ✅ |
| 10 | CI skeleton configured | `.github/workflows/ci.yml` (build-test matrix, format, static-analysis) | ✅ configured; ⏳ first GitHub run pending push |
| 11 | Unit testing framework configured | Catch2 v3.7.1 vendored + CTest wiring; suites in `tests/lexer`, `tests/diagnostics` | ✅ 60 assertions green |
| 12 | First Hello World prototype planned | Backlog (audit 15, P0/P1) + canonical `examples/hello.dotlk`; lexer prototype already tokenises it | ✅ planned (+ prototype ahead of plan, labelled as such) |
| 13 | M00 review report generated | This `docs/audit/` set (01–15), esp. audit 01 §3 + this checklist | ✅ |
| 14 | Buildable `dotlk` skeleton at M00 end | `dotlk --version` → `dotlk 0.1.0-alpha (M00 skeleton, C++20)`; `check`/`new` work; later verbs milestone-stubbed | ✅ — explicitly **not** a production compiler |

## Exit rule

M01 (spec freeze) starts only after: (a) this checklist's GitHub row
closes (repo pushed, CI green there), or the owner explicitly accepts
local-only M00 evidence in writing; and (b) the audit-03 §5 open
decisions are dispositioned. Skipping to M02 parser work before the
freeze is exactly what the freeze exists to prevent.
