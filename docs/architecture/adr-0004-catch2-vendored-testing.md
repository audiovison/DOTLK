# ADR-0004: Catch2 v3.7.1 amalgamated, vendored for the test suites

- **Status:** Accepted for M00; packaging revisit tracked (backlog B3)
- **Date:** 2026-12-28

## Context

The stack (blueprint §3.2) calls for GoogleTest or Catch2. M00 needs
a framework that builds identically offline (sandbox/CI without
network fetches) and on modest hardware.

## Decision

- Vendor the Catch2 v3.7.1 *amalgamated* distribution
  (`third_party/catch2/catch_amalgamated.hpp/.cpp`, Boost Software
  Licence 1.0, licence text kept alongside) as a static library used
  **only** by test targets.
- CTest is the test runner; test code includes only
  `catch_amalgamated.hpp`.
- Replacing vendoring with `find_package(Catch2)` (system/vcpkg) is
  a packaging decision for M16/M17 — an ADR amendment then, no test
  code changes needed.

## Consequences

- Zero network dependency and one compile of the framework TU
  (cached in CI).
- ~950 KB of vendored third-party code in-tree, clearly quarantined
  under `third_party/` and never linked into shipped targets.
