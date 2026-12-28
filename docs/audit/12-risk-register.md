# DOTLK Audit 12 — Risk Register

- **Status:** Assessment (blueprint §12 + audit findings). L/I =
  likelihood/impact (H/M/L), reviewed at each milestone gate.

| # | Risk | L | I | Mitigation (owner) |
| --- | --- | --- | --- | --- |
| R1 | Compiler complexity outruns the project's ability to test it | H | H | Small independent modules; compile-pass/fail corpora as gates; milestone freeze discipline (01, 17) |
| R2 | Memory-safety bugs in the compiler itself (C++ implementation) | M | H | Warnings-as-errors, sanitizers in CI from M06, fuzzing from M02, code review for checker code (17, 18) |
| R3 | LLVM dependency churn breaks builds | M | M | Version pinning per release line + compatibility tests before pin moves (07, 16) |
| R4 | Slow compile times (Catch2 TU, future stdlib, LLVM) | M | M | Amalgamated TU compiled once/cached; incremental builds; unity-build decisions measured, not assumed (16, 19) |
| R5 | AI-generated code defects slipping review | M | H | Human approval, mandatory tests, one-owner-per-file rule (01) |
| R6 | Windows/Linux divergence discovered late | M | H | CI matrix from M00 (both OSes), platform layer isolation (09, 16) |
| R7 | Package-ecosystem supply-chain attack (M14+) | M | H | Lockfiles + checksums from day one of the pkg manager, no install scripts phase 1, dep review (13, 18) |
| R8 | Scope expansion (Audio/Game/OS pulled into 1.0) | H | H | LANGUAGE_SPEC §4 non-goals; ecosystem programmes gated post-1.0 (01) |
| R9 | CI quota exhaustion on free tier | M | L | Caching, selective triggers, no LLVM-from-source, docs-path filters (16) |
| R10 | GitHub org/repo unavailable or name taken (`dotsoftwarelk/DOTLK` unverified) | ? | M | Verify at repo-creation time (audit 15 §4); fallback: personal account + transfer, or alternate org name — owner decision, recorded in ADR |
| R11 | Credential leakage (chat-pasted tokens, committed secrets) | M | H | No-token-in-chat rule, `gh auth login` flow, secret scanning on the repo, revoke-first habit (18). *Already materialised once in the prior project — hence the hard rule.* |
| R12 | Spec/impl drift (docs promise, compiler differs) | M | H | Examples must compile/run per claim (dept 20 builds doc examples); spec↔test sync rule (02, 17) |
| R13 | Ownership/lifetime checker too strict (unusable) or too lax (unsafe) | M | H | Rule-pair corpora as arbiter; inference-first lifetimes; M01 freeze review with worked systems examples (08) |
| R14 | Sandbox/toolchain gaps mask portability bugs (no clang/ninja/LLVM locally) | M | M | CI is the portability oracle (matrix + clang-format/tidy jobs); local g++/Make build is explicitly not the whole claim (16) |

## Critical architecture decisions (blueprint §12 — endorsed)

No C++-replacement compiler before the language is defined · freeze
core syntax before advanced features · small working compiler before
generics/concurrency · no unsafe memory features without semantics ·
frontend independent of LLVM · spec and tests evolve together · no
proprietary-environment dependence.
