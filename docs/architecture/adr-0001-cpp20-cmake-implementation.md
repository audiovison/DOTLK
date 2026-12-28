# ADR-0001: Compiler implemented in C++20, built with CMake

- **Status:** Accepted (blueprint decision, recorded at M00)
- **Date:** 2026-12-28

## Context

DOTLK's compiler must be a long-lived, hackable codebase whose backend
(M06+) consumes LLVM's C++ API, and whose contributors are expected to
come largely from the C/C++ systems world DOTLK targets.

## Decision

- Implementation language: **C++20** (standard library only for the
  frontend; no extensions, `CMAKE_CXX_EXTENSIONS OFF`).
- Build system: **CMake ≥3.28** with presets (Linux/Windows/macOS),
  Ninja as the preset generator, Make/VS generators still supported
  by the same `CMakeLists.txt`.
- Warnings-as-errors by default; `compile_commands.json` exported.

## Consequences

- LLVM C++ API integration is direct (no FFI shim layer to maintain).
- Compiler contributors need working C++20; README documents the exact
  minimums (GCC ≥13 / Clang ≥16 / MSVC ≥19.38).
- A future self-hosting port (compiler written in DOTLK) remains a
  post-1.0 option; nothing in the M00 structure forbids it, and the
  stdlib bootstrap test (audit 13 §4) is designed to prove the
  language against its own library first.
