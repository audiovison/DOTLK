# DOTLK Audit 08 — M00–M21 Development Roadmap

- **Status:** Plan (blueprint §6 estimates are *planning durations,
  not delivery dates*). Milestones are sequential gates — “Do not skip
  milestones. Do not mark complete without evidence” (Master Directive §7).
  Workstreams may overlap only after the preceding gate passes.

| MS | Deliverable | Est. | Owner depts | Acceptance (short) |
| --- | --- | --- | --- | --- |
| M00 | Project foundation | 2w | 01, 16, 17 | Skeleton `dotlk` builds; CMake+CTest green; specs/ADRs/CI skeleton — **this delivery, local evidence** |
| M01 | Language specification | 3w | 02, 01 | SPEC set frozen; open decisions (audit 03 §5) dispositioned |
| M02 | Lexer & Parser | 4w | 04 | Grammar corpus parse/fail behaviour green |
| M03 | AST & diagnostics (full) | 3w | 03, 04 | Span diagnostics end-to-end; AST golden tests |
| M04 | Semantic analysis | 4w | 05 | Scoping/module/const rules with corpora |
| M05 | Type system | 5w | 06 | Type corpus pass/fail pairs; Result/Option typed |
| M06 | LLVM integration | 5w | 07 | Pinned LLVM; HELLO emits LLVM IR; codegen tests |
| M07 | Native executable generation | 4w | 07, 16 | Hello World native binary runs on Win+Linux; `dotlk run` works |
| M08 | Memory & ownership | 6w | 08, 09 | Checker rule pairs + allocator/arena runtime tests |
| M09 | Runtime system | 4w | 09 | Runtime ABI frozen v1; runtime test suite |
| M10 | Standard Library Core | 6w | 10, 11 | Core modules (audit 06) with docs+tests |
| M11 | Generics & advanced types | 6w | 06, 07 | Monomorphised generics corpus; SIMD surface design |
| M12 | Concurrency | 5w | 12 | Tasks/channels/threading stress-clean |
| M13 | C interop / FFI | 4w | 11 | C library called from DOTLK + callback both directions |
| M14 | Package manager | 5w | 13 | `dotlk add` + lockfile reproduces a sample app |
| M15 | LSP / IDE support | 6w | 14 | Diagnostics/navigation in a real editor |
| M16 | Debugger & profiling | 5w | 15 | Debug symbols + breakpoint/step on samples |
| M17 | Windows/Linux support (harden) | 6w | 16, 09 | Clean-environment installers both OSes |
| M18 | Security & optimisation | 5w | 18, 19 | Audit clean; perf baselines recorded vs C++ (same workload/flags/hw or no claim) |
| M19 | Multimedia & graphics APIs | 8w | 21 | `std/multimedia` foundations with stable APIs |
| M20 | Production QA & stabilisation | 8w | 17, 18, 01 | Release quality gates (audit 09 §3) all green |
| M21 | DOTLK 1.0 release | 3w | 01, 16 | Frozen spec/ABI/stdlib tracks; checksummed artifacts |

## Release strategy (blueprint §6)

- **M00–M07 Compiler Alpha** — basic language → native executable.
- **M08–M13 Systems Beta** — memory model, runtime, FFI, concurrency.
- **M14–M18 Developer Ecosystem** — packages, IDE, debug, platforms.
- **M19–M20 Production Candidate** — multimedia foundations, security, QA.
- **M21 DOTLK 1.0** — stable spec/compiler/stdlib + official release.

## Dependency order (detail in audit 13)

M00 → M01 → M02 → M03 → M04 → M05 → M06 → M07 is a strict chain
(each needs the previous one's artifacts). M08 needs M05's type
vocabulary. M09 needs M08's allocator design. M11 needs M05+M08.
M14 needs M07 (working `dotlk build`) + M10 (stdlib worth packaging).
M15 needs M03 (diagnostics shape) + M05. Nothing in M14–M19 may start
“properly” before M07 — ecosystem work on a compiler that cannot yet
produce a binary is waste.

## Current position

**M00 complete locally** (see audit 14 checklist for itemised
evidence and the one GitHub-side caveat). Next gate: M01 freeze review.
