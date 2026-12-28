# DOTLK Audit 10 — CI/CD Architecture

- **Status:** Skeleton implemented in this repo
  (`.github/workflows/ci.yml`); it has **not yet run on GitHub**
  (no repository/push yet — audit 01). The identical build/test
  commands pass locally (audit 09 §4); CI is the same steps on
  hosted runners.

## 1. Pipeline (blueprint §9 flow)

```text
PR / push ─▶ format check ─▶ configure (CMake preset) ─▶ build
          ─▶ CTest (unit + integration) ─▶ static analysis (report)
          ─▶ [merge after human approval] ─▶ release job (M21 only,
             artifacts + SHA-256 checksums, approval-gated)
```

## 2. Jobs as configured (M00)

| Job | Runner | Steps |
| --- | --- | --- |
| `build-test` | ubuntu-latest + windows-latest (matrix) | checkout → install CMake/Ninja tooling already on image (apt `ninja-build` on Linux) → `cmake -S . -B build -G Ninja` (Linux) / default VS generator (Windows) → build → `<build>/dotlk check examples/*.dotlk` → `ctest` |
| `format` | ubuntu-latest | install `clang-format` → `clang-format --dry-run --Werror` over `compiler/` + `tests/` sources (style: repo `.clang-format`) |
| `static-analysis` | ubuntu-latest | configure with `CMAKE_EXPORT_COMPILE_COMMANDS=ON` → `clang-tidy` over first-party sources. **Report-only at M00** (`continue-on-error`); becomes blocking once the ruleset is tuned at M02 — recorded honestly, not hidden |

Caching: compiler/CMake caches via `actions/cache` keyed on
`CMakeLists.txt` + preset files. LLVM is **not** built in CI (M06
uses prebuilt pinned packages); no LLVM step exists until M06 adds
one — an LLVM job that installs nothing would be theatre.

## 3. Cost posture (blueprint §9)

GitHub-hosted runners only · incremental builds (no clean builds per
PR except a weekly full-matrix sanity job to add at M07) · selective
triggers (docs-only changes skip the Windows job via path filters —
add when the repo has history to measure) · artifacts uploaded only
for release jobs, short retention · vendored Catch2 removes a network
fetch from every run.

## 4. Release pipeline (designed, M21)

Versioned tag → approval → clean-room rebuild (reproducible: pinned
toolchain containers/images per platform) → artifact + `SHA256SUMS`
→ GitHub Release with the four version tracks named
(COMPATIBILITY_POLICY) → installer packages (M17 lineage). Release
publishing requires explicit owner approval (governance rule).

## 5. Secrets & permissions

CI needs **no** long-lived secrets at M00 (public repo, cached deps).
Workflow `permissions:` are minimised per job; any future signing
keys (M21) live in Actions secrets/environment protection, never in
the repo. The invalid chat token from the prior project plays no
role here and must not be added as a secret “just in case”.

## 6. Acceptance to call CI “done” at M00

First push to GitHub → `build-test` green on ubuntu+windows →
format job green → static-analysis report attached/visible. Until
that push happens, CI status is *configured, locally-equivalent
commands verified* — phrased exactly that way in the README.
