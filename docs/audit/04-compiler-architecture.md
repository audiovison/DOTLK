# DOTLK Audit 04 — Compiler Architecture Document

- **Status:** Architecture + M00 skeleton. Frontend pipeline modules
  arrive M02–M06 in the order below. **Do not skip milestones.**

## 1. Pipeline

```text
Source (.dotlk)
 → Lexer            ✅ prototype in M00 (full grammar M02)
 → Parser → AST     M02/M03
 → Semantic Analysis (names, modules, const-eval)   M04
 → Type Checker     M05
 → Ownership/Lifetime Checker   M08 (vocabulary designed M04/M05)
 → HIR → MIR        M06 (pre-LLVM, DOTLK-owned IRs)
 → LLVM IR Generator ──▶ LLVM Optimiser ──▶ Target Codegen   M06/M07
 → Linking (platform linker driven by the driver)             M07
```

HIR = high-level IR close to AST semantics (typed, ownership-annotated).
MIR = mid-level, lowered toward register/buffer operations LLVM will
optimise. Keeping *both* DOTLK-owned (instead of AST→LLVM directly)
is what lets ownership checking (M08) and the Audio/Graphics-relevant
lowerings (SIMD, M11+) happen before LLVM sees code — and what keeps
a future non-LLVM backend possible (blueprint §12).

## 2. Module map (owner · milestone · M00 state)

| Module | Owner dept. | Milestone | M00 state |
| --- | --- | --- | --- |
| Diagnostics | Compiler Core (03) | M03 (shape M00) | ✅ `compiler/diagnostics/Diagnostic.hpp`: severity/span/hint/render + bag |
| Lexer + tokens | Lexer/Parser (04) | M02 | ✅ prototype: keywords, literals, comments, operators, spans, recovery-by-diagnostic |
| Parser + AST | Lexer/Parser (04) / Compiler Core (03) | M02/M03 | Directory reserved; grammar in SYNTAX_SPEC |
| Semantic/Scope | Semantic (05) | M04 | Reserved |
| Type checker | Type System (06) | M05 | Reserved |
| HIR/MIR | LLVM Backend (07) | M06 | Reserved |
| Ownership/lifetimes | Memory (08) | M08 | Spec: MEMORY_MODEL.md |
| LLVM codegen | LLVM Backend (07) | M06/M07 | Stub header only; `DOTLK_WITH_LLVM` OFF ⇒ no LLVM linked |
| Driver/CLI | Compiler Core (03) | M00→M15 | ✅ `dotlk --version/check/new`; later verbs milestone-stubbed honestly |

## 3. Driver command status (verified behaviour)

| Command | M00 behaviour | Real implementation |
| --- | --- | --- |
| `dotlk check f.dotlk` | Lexical check + diagnostics, exit 0/1/2 | Parser-aware check in M02 |
| `dotlk new <name>` | Scaffolds `dotlk.toml` + `main.dotlk` | Templates grow M14 |
| `dotlk build/run` | Lex-checks file, then reports M06/M07, exit 1 | M06/M07 |
| `dotlk test/add/fmt/doc/debug` | Reports its milestone, exit 1 | M14/M15/M16 |

## 4. LLVM integration strategy (Master Directive §5–6)

- **Pin per release line.** The exact LLVM version is chosen at M06
  kickoff against then-current LTS/prebuilt availability in CI images,
  then pinned in CMake (`find_package(LLVM REQUIRED CONFIG)` +
  version assertion) and in CI setup — never “latest floating”.
- **Isolation.** Only `compiler/codegen` includes LLVM headers
  (enforced by review + the CMake option structure already in M00).
- **Caching.** CI uses prebuilt LLVM packages; DOTLK CI never builds
  LLVM from source (blueprint §9 cost rule).
- **Compatibility tests.** Each LLVM bump must pass the full
  compile-pass corpus + codegen tests before the pin moves (M06/M18).
- **Licence.** LLVM is Apache-2.0 WITH LLVM-exception; record the
  notice in release artifacts (audit 12).

## 5. Diagnostics design

Span-accurate (byte offset + line/col), severity + message + optional
hint, rendered identically by CLI/tests/future LSP because diagnostics
are data (`DiagnosticBag`). Machine-readable (JSON) serialisation is
designed with the LSP milestone (M15) but the datatype already
supports it. Diagnostic *wording* is not API-stable pre-1.0
(COMPATIBILITY_POLICY §2).

## 6. Risks

Compiler complexity outrunning test corpora (mitigation: compile-pass/
fail suites are milestone gates) · HIR/MIR over-engineering before M02
proves the AST (mitigation: M06 entry requires M02–M05 evidence) ·
LLVM version churn (pinning + isolation above) · C++ implementation
bugs in the compiler itself (warnings-as-errors, sanitizers in CI from
M06, fuzzing parser from M02 — audit 09).
