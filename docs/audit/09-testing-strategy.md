# DOTLK Audit 09 — Testing Strategy

- **Status:** Policy + M00 implementation. Later suites are milestone
  gates (audit 08), designed here so “done” is never a vibe.

## 1. Principles

Correctness over speed · every fixed compiler bug gets a regression
test · compile-pass **and** compile-fail corpora (a checker that
accepts everything passes pass-tests trivially — fail-tests are the
point) · never claim a test passed without execution evidence ·
golden outputs are independent oracles where feasible (e.g. C
reference calculations for numeric/stdlib behaviour).

## 2. Categories (blueprint §7 / Master Directive §13)

| Category | Target | Starts |
| --- | --- | --- |
| Lexer unit tests | all defined tokens, spans, diagnostics | ✅ M00 (12 Catch2 cases, 60 assertions) |
| Parser tests | valid + invalid syntax corpora | M02 |
| AST tests | golden trees for examples | M03 |
| Semantic tests | scoping/module/const rules | M04 |
| Type checker | correct diagnostics per error class, pass/fail pairs | M05 |
| Memory/ownership | one fail + one pass per rule | M08 |
| Code generation | executable output correctness (run the binary!) | M06/M07 |
| Runtime tests | allocators, platform layer, std core APIs | M09/M10 |
| FFI tests | C libs called both directions, ownership contracts | M13 |
| Integration | whole-programme samples (`dotlk new`→build→run) | M07+ |
| Regression | every past bug, permanently | M03+ |
| Cross-platform | Windows + Linux clean-environment runs | M07+ (CI matrix M00) |
| Performance | baselines + regression tracking; comparisons only same-hw/flags/workload | M07 baselines, M18 gates |
| Security | `cargo`-equivalent dep audits for C++ (tooling per audit 12), static analysis | M00 CI skeleton |
| Fuzzing | lexer/parser robustness (libFuzzer/AFL-style harness in CI nightly) | M02 (lexer), M03 (parser) |

## 3. Release quality gates (blueprint §7 — all must hold for M21)

Zero known critical compiler bugs · all mandatory tests pass · no
unresolved critical security findings · understandable diagnostics ·
reproducible release builds · Windows+Linux clean-environment tests ·
spec matches implementation · artifacts checksummed.

## 4. M00 evidence (this delivery, reproducible)

```bash
cmake -S . -B build/m00 -DCMAKE_BUILD_TYPE=Debug
cmake --build build/m00            # -Wall -Wextra -Wpedantic -Werror clean
ctest --test-dir build/m00         # 4/4: unit, --version, check hello, check vector2
./build/m00/dotlk_tests            # All tests passed (60 assertions in 12 test cases)
```

Framework: Catch2 v3.7.1 amalgamated, vendored under
`third_party/catch2/` (BSL-1.0, licence file included) so M00 builds
need no network; CTest is the runner. Replacing vendoring with
`find_package(Catch2)` is a packaging decision for M16/M17, tracked in
the backlog — the test *code* does not change either way.

## 5. Test directories (blueprint §8)

`tests/lexer` + `tests/diagnostics` real now; `parser`,
`compile-pass`, `compile-fail`, `runtime`, `integration`, `regression`
reserved with owners (see their `.gitkeep` files). Fuzz harnesses live
beside the parser suite from M02.
