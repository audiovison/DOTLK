# ADR-0003: The DOTLK frontend must not depend on LLVM

- **Status:** Accepted
- **Date:** 2026-12-28

## Context

If parser/semantic/types code includes LLVM types, DOTLK can never
change backends, and every frontend iteration is slowed by LLVM
compile times. The blueprint (§12) requires the frontend to stay
independent so another backend can be added later.

## Decision

- Lexer, parser, AST, semantic analysis, type checker, HIR and MIR
  own their types and must not include LLVM headers.
- Only `compiler/codegen` may include/link LLVM, and only under
  `DOTLK_WITH_LLVM=ON` (CMake structure in M00 already enforces the
  link boundary; inclusion discipline is review-enforced).
- HIR/MIR are DOTLK-owned IRs (audit 04 §1), not LLVM IR wrappers.

## Consequences

- M00–M05 progress is measurable without LLVM installed (true in this
  repo's sandbox, which has none).
- A future alternative backend reuses everything except `codegen`.
- Slight upfront design cost for HIR/MIR — accepted deliberately.
