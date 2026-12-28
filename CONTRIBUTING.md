# Contributing to DOTLK

DOTLK is built milestone-by-milestone (audit 08). Contributions that
respect the gates are welcome; contributions that jump gates will be
asked to wait — that discipline is what keeps a compiler project sane.

## Workflow

- Branches: `main` (stable) · `develop` (integration) · `feature/*` ·
  `fix/*` · `release/*` · `hotfix/*`. Never force-push protected
  branches; never delete branches/tags without owner approval.
- PRs must include: purpose, milestone + department (audit 07/08),
  technical changes, **test evidence (exact commands + results)**,
  build evidence per platform touched, documentation impact, and
  known limitations. Use the PR template.
- One owning department per source file — coordinate before touching
  another department's files (prevents agent/human conflicts).
- Architecture changes need an ADR (`docs/architecture/`); spec
  changes need Language Design (dept 02) review and must keep the
  spec ↔ tests in sync.

## Before you push

```bash
cmake -S . -B build/m00 -DCMAKE_BUILD_TYPE=Debug
cmake --build build/m00
ctest --test-dir build/m00 --output-on-failure
./build/m00/dotlk check examples/hello.dotlk examples/vector2.dotlk
# clang-format touched C++ files with the repo .clang-format
```

## Hard rules

- **Never commit credentials** — no tokens in code, commits, remotes
  in shared clones, issues, or chat logs. If one is exposed, revoke
  it first, rotate, then discuss. (This rule was learned the hard way
  on a predecessor project; it is permanent.)
- No placeholder implementations claimed as complete; stub commands
  must name their milestone (see the driver).
- No LLVM headers outside `compiler/codegen` (ADR-0003).
- Every fixed bug gets a regression test.
- Performance claims need same-workload/flags/hardware benchmarks —
  never superiority claims by assertion.
