# ADR-0002: LLVM is version-pinned per release line, never floating

- **Status:** Accepted (strategy; exact pin chosen at M06 kickoff)
- **Date:** 2026-12-28

## Context

LLVM APIs and prebuilt availability move every release. A compiler
that tracks “latest LLVM” continuously spends its budget chasing
upstream churn instead of language milestones.

## Decision

- Each DOTLK release line pins **one** LLVM version in CMake
  (`find_package(LLVM REQUIRED CONFIG)` + version assertion once M06
  lands) and in CI setup (prebuilt packages only — CI never builds
  LLVM from source).
- Moving the pin requires: full compile-pass/codegen suites green on
  Windows+Linux, recorded in the pin-change PR.
- The M00–M05 frontend builds and tests with `DOTLK_WITH_LLVM=OFF`
  and no LLVM installed at all.

## Consequences

- Reproducible builds and bisectable backend bugs.
- Periodic, deliberate pin-bump work packages (budgeted in M06/M18),
  instead of surprise breakage.
