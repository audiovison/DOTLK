# DOTLK Error Handling (draft)

- **Status:** Draft for M01/M05. `Result`/`Option` are the language
  mechanism; panics/traps are for invariant failures only.

## 1. The two types

```text
enum Option<T>  { Some(T), None }
enum Result<T, E> { Ok(T), Err(E) }
```

(syntax illustrative until M02/M05 freeze enum grammar.)
Operations: pattern matching, combinators in std
(`map`, `and_then`, `unwrap_or`, …), and `?`-propagation *inside
functions returning `Result`* (proposal; `?` token exists in the
lexer). `?` in an `Option` function propagates `None`.

## 2. Rules

- Recoverable failures (I/O, parse, allocation, FFI status) return
  `Result` — never sentinel nulls, never exceptions, never traps.
- Ignoring a `Result` is a warning (must-use), becoming an error in
  `unsafe`/FFI boundary functions (proposal).
- Error types: small enums/structs per API area in std
  (`io::Error` family); error values carry context (path, offset)
  via fields, not formatted-only strings.
- Compiler diagnostics (compile-time) are a separate channel
  (Diagnostic.hpp) — runtime `Result`s never render compiler errors.

## 3. Traps (unrecoverable invariant failures)

Bug-class conditions — index out of bounds, unwrap of `None`/`Err`,
overflow in checked arithmetic, violated internal invariants —
*trap*: in debug builds a diagnostic with source location prints and
the process aborts; in release builds abort is the defined behaviour
(no continuation, no unwinding — see MEMORY_MODEL §5). Traps are bugs
to fix, not a control-flow mechanism; stdlib APIs whose *documented
contract* includes trap conditions must say so per function.

## 4. No exceptions

DOTLK has no exception throwing/catching. Cleanup on error paths uses
RAII destructors on normal returns (including `?` early returns,
which run destructors for owned values leaving scope).

## 5. FFI and C libraries

C return-code conventions map to `Result` at the FFI wrapper (M13);
C callbacks must not propagate DOTLK traps into C (§5 of ABI_SPEC).

## 6. Open decisions

`?` adoption/final semantics · must-use warning vs error default ·
error context chaining API · `panic!`-equivalent naming/syntax for
explicit traps in user code · Result in const/runtime startup contexts ·
structured logging hooks (M18).
