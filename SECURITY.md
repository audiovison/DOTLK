# Security policy

## Reporting

Report vulnerabilities privately to the maintainers — via GitHub
Security Advisories once the repository is public (see audit 15 for
the publish step), or privately to the project owner until then.
Do not open public issues with exploit details, and never include
tokens/keys in a report.

## Supported versions

Pre-1.0: only the latest `main`/`develop` state is supported. There
are no supported release lines until DOTLK 1.0 (M21) — see
COMPATIBILITY_POLICY.md for the eventual policy.

## Project rules

- No credentials in the repository, issues, commits, logs, or chat.
  A pasted/exposed token is treated as compromised: revoke, rotate,
  then audit. Automation uses short-lived `GITHUB_TOKEN` or a secret
  manager — never long-lived PATs in Actions.
- Dependencies are pinned (audit 13 §3) and licence-reviewed
  (dept 13/18); vendored code keeps its licence file in-tree.
- The compiler must never hide its own errors: diagnostics go to
  stderr with spans; crashes are bugs (fuzzing from M02, audit 09).
- Future: package manager (M14) ships lockfiles + checksums and no
  install scripts in phase 1; release artifacts carry SHA-256
  checksums and reproducible-build verification (M21).
