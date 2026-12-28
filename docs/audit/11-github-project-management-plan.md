# DOTLK Audit 11 — GitHub Project Management Plan

- **Status:** Plan + in-repo artifacts (branch rules, templates, labels
  to create). GitHub-side settings (Projects boards, branch protection)
  can only be applied by the repo owner once the repository exists —
  exact owner steps are in audit 15 §4. Nothing here is claimed done
  on GitHub yet.

## 1. Repository

Proposed: `github.com/dotsoftwarelk/DOTLK` (availability unverified,
audit 01). Public, MIT. Default branch `main`.

## 2. Boards (blueprint §10)

| Board | Purpose |
| --- | --- |
| Product Roadmap | M00–M21 milestones as items with gates (audit 08) |
| Compiler Engineering | Frontend/backend issues (depts 03–08) |
| Language Specification | Spec decisions, freeze tracking (dept 02) |
| Runtime & Standard Library | Runtime/stdlib work (depts 09–12) |
| QA & Security | Defects, audits, fuzz triage (depts 17–18) |
| Developer Experience | Tools/LSP/debugger/packages (depts 13–15) |
| Release Management | Versions, artifacts, checksums (dept 16) |

## 3. Labels (create on repo setup)

```text
type:feature  type:bug  type:security  type:performance  type:documentation
area:compiler area:parser area:backend area:runtime area:stdlib area:tooling
priority:critical priority:high priority:medium priority:low
```

Every issue additionally carries milestone + owning department in its
body template (`.github/ISSUE_TEMPLATE/` ships bug/feature templates
with those fields).

## 4. Branching & PR rules (blueprint §8/§10)

`main` stable · `develop` integration · `feature/*` · `fix/*` ·
`release/*` · `hotfix/*`. Rules: PR template (in-repo) requires
purpose, milestone, test/build evidence, docs impact, known
limitations · human approval before merge · **never force-push or
delete branches/tags** without explicit owner approval · branch
protection on `main`/`develop`: required CI checks (`build-test`
both OSes) + required reviews (owner setting, audit 15).

## 5. Tags & releases

Planned line: `v0.1.0-alpha` (M07) → `v0.2.0-alpha` → `v0.5.0-beta`
→ `v0.8.0-rc1` → `v1.0.0` (M21), each naming the four version tracks
(COMPATIBILITY_POLICY). No tag is created at M00 — the first tag
follows the first green CI on GitHub.

## 6. Governance (Master Directive §11/§16)

Agents inspect/propose and work on isolated branches; architecture
changes need Chief Architect approval (ADR); spec changes need dept-02
review; all changes need tests; destructive operations and production
releases need explicit human authorization. File ownership: one
department per source file (audit 07) to prevent agent conflicts.
