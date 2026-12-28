# DOTLK Compatibility Policy (draft)

- **Status:** Draft; binding from the first tagged alpha (M07 gate)
  and frozen at DOTLK 1.0 (M21). Until then, breaking changes are
  allowed but must be recorded in CHANGELOG + an ADR.

## 1. Version tracks (tracked separately, blueprint §8)

| Track | Examples of contents | Bump when |
| --- | --- | --- |
| Language specification | grammar, semantics, type/memory rules | any normative change |
| Compiler implementation | driver, diagnostics text, perf | any release |
| Runtime ABI | runtime entry points, allocation interface, trap behaviour | ABI-affecting change |
| Standard library API | `std.*` public surface | API add/remove/change |

A DOTLK release (alpha/beta/1.0) names the four track versions it
ships; binaries are guaranteed only within their compiled
spec+ABI combination.

## 2. Semantic versioning (from first alpha)

Pre-1.0 tags follow the blueprint plan (`v0.1.0-alpha`, …): MINOR =
new milestone capability, PATCH = fixes only. At 1.0.0: MAJOR =
breaking spec/ABI/stdlib change, MINOR = backward-compatible
addition, PATCH = fixes. Diagnostics wording is *not* API-stable
pre-1.0; diagnostic *codes* (once introduced) will be.

## 3. Deprecation (post-1.0 proposal)

Features are marked deprecated for at least two MINOR releases
before removal in a MAJOR. Deprecated items warn at compile time.
No silent removals; CHANGELOG + migration notes per MAJOR.

## 4. Platform support tiers

| Tier | Platforms | Guarantee |
| --- | --- | --- |
| 1 | Windows x86-64, Linux x86-64 | CI-built and tested every release; blockers stop releases |
| 2 | macOS ARM64 + x86-64 | CI-built/tested from M17; best-effort release notes until 1.0 |
| 3 | Android ARM64 (cross) | cross-compile smoke builds only until a dedicated milestone |

“Supported” means demonstrated by builds/tests (blueprint §10) —
a platform with no CI evidence is not claimed.

## 5. Stability promises by milestone gate

- M07 (Compiler Alpha): spec *draft* frozen for examples in-tree;
  breaking syntax changes still allowed with corpus migration.
- M13 (Systems Beta): FFI/ABI surface frozen for interop partners.
- M20 (Production Candidate): full freeze candidate; only fixes.
- M21 (1.0): this policy + spec + ABI + stdlib API frozen per §2–3.

## 6. Project-internal compatibility

Milestone work must keep `examples/` and the compile-pass corpus
building at every gate (P00-09-style evidence in audit/08). Internal
refactorings that change diagnostics must update golden tests in the
same PR.
