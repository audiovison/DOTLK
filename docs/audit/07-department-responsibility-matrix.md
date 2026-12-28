# DOTLK Audit 07 — Department Responsibility Matrix (21 departments)

- **Status:** Organisation design (Master Directive §3). The blueprint
  §5 lists 15 departments; the Master Directive expands to 21 — this
  matrix uses the 21 (superset) so no responsibility is orphaned.
- **Operating rule (blueprint §5/§10):** one owner per source file;
  AI agents work on isolated branches; a human owner keeps final
  approval. One person/agent may cover several departments, but the
  accountability split stays.

| # | Department | Responsibilities | Key deliverables | Depends on | Tests owned | Acceptance signal |
| --- | --- | --- | --- | --- | --- | --- |
| 01 | Chief Software Architect | Architecture, ADRs, milestone gates, freeze decisions | ADRs, gate verdicts | all | gate reviews | No milestone marked done without evidence |
| 02 | Language Design | Syntax/spec evolution, example corpus | SPEC docs (`docs/specification/`) | 01, 05, 06 | spec examples | M01 freeze signed off |
| 03 | Compiler Core | Driver, pipeline integration, diagnostics engine | `compiler/driver`, `compiler/diagnostics` | 04–08 | driver/CLI tests | `dotlk` commands behave per spec matrix |
| 04 | Lexer & Parser | Lexer, tokens, parser, AST | `compiler/lexer`, `compiler/parser`, `compiler/ast` dirs | 02 | lexer/parser suites | Valid/invalid corpora behave (M02) |
| 05 | Semantic Analysis | Scoping, name/module resolution, const-eval design | `compiler/semantic` | 04 | semantic compile-fail cases | Name errors are span-accurate (M04) |
| 06 | Type System | Types, inference, traits/generics design | `compiler/types` | 05 | type compile-fail/pass pairs | Type corpus green (M05) |
| 07 | LLVM Backend | HIR/MIR, LLVM IR gen, optimisation, linking | `compiler/hir|mir|codegen` | 06, 08 | codegen + parity tests | Native executables run correctly (M07) |
| 08 | Memory & Ownership | Ownership/borrow/lifetime checker + allocator design | checker (in semantic/types seam) + `std/memory` design | 06 | ownership corpora | Rule pairs pass/fail as specified (M08) |
| 09 | Runtime | Allocators, arenas, platform layer, runtime ABI | `runtime/` | 07 | runtime tests | ABI tests + stress green (M09) |
| 10 | Standard Library | `std/core…io/math/collections` APIs | `std/*` (M10 set) | 09 | std runtime tests | API suites + docs per module |
| 11 | Systems & FFI | OS/networking/process surface, C interop | `std/system|filesystem|networking|process`, FFI design | 09, 10 | FFI tests (M13) | C examples link/run (M13) |
| 12 | Concurrency | Threads/tasks/channels, sync primitives | `runtime/concurrency`, `std/concurrency|synchronization` | 09 | concurrency stress | Stress + TSan-style runs clean (M12) |
| 13 | Package Manager | Manifest, resolver, lockfile, registry client | `tools/package-manager` | 03, 10 | resolver fixtures | Reproducible resolution (M14) |
| 14 | IDE & Language Server | LSP server, editor integration | `tools/lsp` | 03–06 | LSP protocol tests | Diagnostics/hover in a real editor (M15) |
| 15 | Debugger & Profiling | Debug info, debugger protocol, profilers | `tools/debugger` | 07, 09 | debug-info tests | Breakpoint/step test on samples (M16) |
| 16 | Build & DevOps | CMake presets, CI/CD, release pipelines/checksums | `.github/workflows`, `scripts/` | all | CI itself | Green matrix + reproducible artifacts (M21) |
| 17 | Quality Assurance | Test strategy, corpora, fuzzing, release gates | `tests/` suites, fuzz jobs | all | everything below dept level | Gates in audit 09 enforced |
| 18 | Security | Dependency/licence review, threat model, crypto policy | audits, SECURITY.md process | 10, 13 | security scans, fuzz triage | Zero critical findings at gates |
| 19 | Performance | Benchmarks vs baselines, optimisation budgets | `benchmarks/` | 07, 09, 10 | perf regressions | No unexplained regressions (M18) |
| 20 | Documentation | Spec publication, tutorials, API docs generation | `docs/`, `tools` doc pipeline input | 02, 10 | doc-example builds | Examples in docs compile/run per claim |
| 21 | Ecosystem & Multimedia | Packages UX, DOTLK Audio/Game/Graphics/Compute programmes | `std/multimedia`, ecosystem specs | 10–12 | multimedia suites | Separate-programme gates (M19+) |

## Management rules (from blueprint §10 + Master Directive §16)

- Architecture changes: Chief Architect (01) approval + ADR.
- Specification changes: Language Design (02) review, sync with tests.
- PRs: human approval before merge; agents never force-push or delete
  branches/tags; stable releases need explicit owner approval.
- Every issue carries: milestone, department, priority, owner,
  dependencies, acceptance criteria (audit 11 labels enforce this).
