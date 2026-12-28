# DOTLK Audit 15 — Implementation Backlog & Exact Next Actions

- **Status:** Prioritised backlog from the audit. Owner = department
  (audit 07). “Acceptance” must produce runnable evidence.

## 1. P0 — immediately after this delivery

| # | Item | Dept | Acceptance |
| --- | --- | --- | --- |
| B1 | Create/verify GitHub repo `dotsoftwarelk/DOTLK` (or owner-chosen fallback) and push this repo; enable branch protection (required: build-test ×2 OS, 1 review) | 16 + owner | CI green on GitHub; protection rules visible |
| B2 | M01 freeze review: disposition audit-03 §5 decisions (classes, impl syntax, match, generics syntax, `?`, i128, `extern` syntax, prelude); record ADRs; freeze SYNTAX_SPEC v0.1 | 01, 02 | Signed spec v0.1; lexer keyword set updated if decisions change it |
| B3 | Replace vendored-Catch2 note with a packaging decision (keep vendored vs `find_package`) | 16, 17 | ADR; CI unchanged either way |
| B4 | Author identity/commits hygiene for the public repo (owner name/email; squash-or-keep history decision before first push) | owner, 16 | History as owner intends, pre-push |

## 2. P1 — M02/M03 (after freeze)

| # | Item | Dept | Acceptance |
| --- | --- | --- | --- |
| B5 | Parser for module/fn/struct/enum-let-var-const-return-if exprs per frozen grammar + AST types | 04 | `tests/parser` corpus pass/fail; both examples parse to golden ASTs |
| B6 | Full diagnostics engine (codes, spans everywhere, JSON-ready datatype) | 03 | Diagnostic goldens; CLI check is parser-aware |
| B7 | Lexer fuzz harness in nightly CI | 17 | Fuzz job runs; crashes = bugs with regression tests |
| B8 | `dotlk fmt` design spike (style rules from `.clang-format`-equivalent DOTLK style) | 14, 03 | Spike report; implementation stays M15 |

## 3. P2 — M04–M07 foundation arc

Semantic analysis + scoping (05) · type checker with Result/Option
and inference rules (06) · HIR/MIR design freeze (07) · LLVM pin
decision + CI prebuilt install (07, 16) · LLVM IR for hello-world +
codegen execution tests (07) · `dotlk build/run` real on Linux then
Windows (03, 07) — **M07 gate = the blueprint's Compiler Alpha**.

## 4. Exact owner commands to publish this repo (no token in chat)

On the owner's machine, in the downloaded `DOTLK/` folder:

```bash
git config user.name "Your Name"
git config user.email "you@your.email"
# (optional, before first push) review: git log --oneline

gh auth login        # browser flow; scopes: repo + workflow if asked
gh repo create dotsoftwarelk/DOTLK --public --source=. --remote=origin --push
# fallback if the org doesn't exist / no permission:
#   gh repo create DOTLK --public --source=. --remote=origin --push

gh run watch         # wait for build-test (ubuntu+windows) + format
gh api repos/dotsoftwarelk/DOTLK --jq '{full_name, private, default_branch}'
```

Then reply here with the repo URL (or “CI green”) and M01 freeze can
be scheduled. Main/develop strategy: push `main` first; create
`develop` from it (`git branch develop && git push -u origin develop`)
once branch protection is on.

## 5. Deferred explicitly (not backlog until their gates)

Stdlib implementations (M10) · ownership checker code (M08; spec
work M01/M05 only) · generics (M11) · concurrency primitives (M12) ·
FFI surface (M13) · package manager/LSP/debugger (M14–M16) ·
multimedia (M19) · Audio/Game/OS/Graphics programmes (post-1.0).
