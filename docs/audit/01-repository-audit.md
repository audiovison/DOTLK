# DOTLK Audit 01 — Repository Audit Report

- **Stage:** Initial read-only audit (Master Directive §2), expanded by the
  owner's final instruction (“Token eken hadanna hodatama machn” —
  build it really well) to include the M00 foundation in this delivery.
  The expansion, and its limits, are recorded in §5.
- **Audited:** 2026-12-28, Arena workspace `/home/user`.

## 1. Verified existing state

| Check | Result |
| --- | --- |
| Existing DOTLK repository in workspace | **None.** Workspace contained no project files (the previous PRODOT directory had been deleted at the owner's request in the prior session). |
| Git repo / branches / tags / releases locally | None existed — nothing to preserve or break. |
| Existing source, build config, CI, docs in workspace | None. |
| GitHub `dotsoftwarelk/DOTLK` | **Not publicly visible.** Unauthenticated API calls hit HTTP 403 rate-limiting (shared sandbox IP); a direct web check returned 404 for `/dotsoftwarelk/DOTLK` — the repo does not exist publicly (or is private). Creation is pending owner login (audit 15 §4). |
| `dotsoftwarelk` org/user | Web check: `github.com/dotsoftwarelk` returns HTTP 200 — a profile (org or user) exists; its type could not be confirmed via the rate-limited API. |
| GitHub connector in Arena | Reported **unsupported** (checked in the previous session, unchanged). GitHub access must therefore go through the owner's own `gh`/web login. |
| Previously supplied setup token | Rejected by GitHub (`Bad credentials`) when tried for the previous project, and its chat-transcribed length (39) does not match GitHub's 40-character classic-token format. It is treated as invalid/compromised: **not re-tried, not stored anywhere** (verified by scanning the new repo, 0 hits). Owner action: revoke it if it was ever a real token; never paste tokens in chat again — use `gh auth login` on your own machine. |

## 2. Local toolchain (verified by running it)

| Tool | Version / status |
| --- | --- |
| Git | 2.47.3 |
| g++ | 14.2.0 (C++20 capable) — used for the M00 build |
| CMake | 3.31.6 |
| Make | present (used locally; Ninja is the preset default for contributors/CI) |
| clang / clang++ | **Not installed** in sandbox |
| Ninja | **Not installed** in sandbox (CI installs it; presets document it) |
| LLVM (`llvm-config*`) | **Not installed** — expected: LLVM is M06, skeleton builds with `DOTLK_WITH_LLVM=OFF` |
| `gh` CLI | Present (user-local install from prior session) but **not authenticated** |

## 3. Repository health summary

Greenfield: there is no legacy code, no conflicting deps, no history to
protect — and equally no existing contributors, issues, or CI to audit.
All “existing vs proposed” distinctions in this audit set therefore read:
*existing = the M00 foundation built in this delivery* (lexer prototype,
driver, CMake/Catch2, specs, CI skeleton), *everything else = proposal*.

## 4. Evidence commands (reproducible)

```bash
cmake -S . -B build/m00 -DCMAKE_BUILD_TYPE=Debug
cmake --build build/m00
ctest --test-dir build/m00 --output-on-failure   # 4/4 pass; 60 assertions in 12 Catch2 cases
./build/m00/dotlk check examples/hello.dotlk     # ok: lexical check passed (26 tokens)
```

## 5. Scope-change record

Master Directive §2/§18 = read-only audit, then wait for approval.
The owner's closing instruction overrode this for the first slice:
build well, using the (previously supplied) token. Interpretation
applied here, recorded plainly:

1. Produce the §17 audit deliverables (this `docs/audit/` set). ✅
2. Build the M00 foundation (blueprint §11) — beyond read-only, at the
   owner's direction. ✅ (locally; commands above)
3. GitHub repository creation/push — **blocked**: the only credential
   available was already proven invalid, and guessing credential
   variants is not acceptable. The local repo is push-ready; exact
   owner commands are in report 15 §4.
4. M01+ implementation (parser, semantics, LLVM…) — **not** started;
   M00 is the gate. The lexer in M00 is a prototype that M02 owns.
