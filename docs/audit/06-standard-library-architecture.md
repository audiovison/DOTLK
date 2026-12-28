# DOTLK Audit 06 — Standard Library Architecture

- **Status:** Architecture design. No stdlib code exists yet (M10 is
  `std` *Core*; systems pieces land with their owning milestones).
  Directories for every module below exist in-repo as owned
  placeholders so ownership is unambiguous from M00.

## 1. Layering

```text
DOTLK user code
      │
std/  (language-level APIs: types, collections, io, math, ...)
      │  depends only on the Runtime ABI
runtime/  (C++20 implementation: allocators, platform layer, tasks)
      │
OS / libc / platform SDKs
```

Stdlib code is DOTLK code (once the compiler can compile it — the
stdlib is the compiler's most demanding customer and its best test
corpus) plus a thin runtime layer for primitives the language cannot
express alone (allocation, threading, OS calls).

## 2. Module map (blueprint §4.2)

| Module | Contents (scope sketch) | Milestone | Owner |
| --- | --- | --- | --- |
| `std/core` | primitive re-exports, `Option`/`Result` combinators, basic traits | M10 | Stdlib (10) |
| `std/memory` | allocator interface, arena, box/smart pointers design | M08/M10 | Memory (08) |
| `std/collections` | Vec/Map/Set/Queue-class containers over allocator interface | M10 | Stdlib (10) |
| `std/strings` | UTF-8 string/view ops, formatting | M10 | Stdlib (10) |
| `std/math` | scalar math, float helpers (no fast-math surprises) | M10 | Performance (19) |
| `std/filesystem` | paths, file/dir metadata + ops → `runtime/platform` | M10 | Systems (11) |
| `std/networking` | sockets, streams, DNS (platform layer below) | M10/M17 | Systems (11) |
| `std/concurrency` | threads/tasks/channels surface over runtime | M12 | Concurrency (12) |
| `std/synchronization` | mutex/RW-lock/condvar/atomics wrappers with documented costs | M10/M12 | Concurrency (12) |
| `std/process` | spawn/wait/exit codes, env, args | M10 | Systems (11) |
| `std/system` | OS info, time-of-day/monotonic clocks (§ time split below) | M10 | Runtime (09) |
| `std/time` | durations, instants, formatting-free core | M10 | Stdlib (10) |
| `std/io` | readers/writers, buffered IO, stdio | M10 | Stdlib (10) |
| `std/crypto` | **hashing/signatures via vetted implementations only** | M10 design, later impl | Security (18) |
| `std/testing` | test harness helpers (assert, temp dirs, golden compare) | M10 | QA (17) |
| `std/multimedia` | audio/graphics **separate, stable-API** modules | M19 | Ecosystem (21) |

## 3. Principles (from the directives)

- Allocation visibility: every operation's allocation behaviour is
  documented; allocation-free variants exist for hot paths.
- Errors via `Result` with contextual error types (ERROR_HANDLING).
- No hand-rolled cryptography: `std/crypto` wraps vetted libraries
  with pinned versions, or stays unimplemented — never a home-grown
  cipher (Security dept. owns this veto).
- Multimedia APIs are separate modules with stable APIs (blueprint
  §4.3): DOTLK Audio/Game/Graphics must not destabilise `std/core`.
- Every public API ships with docs + compile-pass/fail + runtime
  tests; API freeze per module is a COMPATIBILITY_POLICY track event.

## 4. Unresolved

Collections initial set (exact types for M10) · allocator
parameterisation syntax · string formatting API shape (the language
has no `print` builtin semantics frozen — `print` in examples is
std.io surface, M02 parser treats it as an ordinary call) ·
networking async model (threads-first proposal) · crypto library
choice + licence review (M10 design gate).
