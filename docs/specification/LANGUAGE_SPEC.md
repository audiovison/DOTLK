# DOTLK Language Specification (draft v0.1)

- **Status:** DRAFT. Not frozen until the M01 specification review.
  The lexer prototype (M00 foundation) tokenises the syntax below;
  parsing/semantics arrive in M02–M05. Examples marked *illustrative*
  are not executable DOTLK yet.
- **Identity:** DOTLK — *Build Anything. Run Everywhere.* A modern,
  compiled, high-performance, general-purpose systems language.
  Source extension: `.dotlk` (proposed in M00; confirm at M01 freeze).

## 1. Design principles (normative goals)

Performance without sacrificing productivity · safety by default with
explicit low-level escape hatches · predictable memory (no mandatory
GC) · cross-platform compiler (Windows/Linux first) · stable spec ·
open-source tooling, reproducible builds, no mandatory paid dependencies.

## 2. Program shape

A DOTLK program is a set of modules. Each file declares one module:

```rust
module hello;

fn main() -> i32 {
    let message: string = "Hello from DOTLK!";
    print(message);
    return 0;
}
```

`fn main() -> i32` is the process entry point; its `i32` result becomes
the process exit code. Module/import rules: `MODULE_SYSTEM.md`.

## 3. Feature matrix (design intent vs milestone)

| Feature | Design | Milestone |
| --- | --- | --- |
| Variables `let` / `var` / `const` | `let` immutable, `var` mutable, `const` compile-time constant | M02–M04 |
| Functions `fn`, first-class values later | typed signatures, inference where unambiguous | M02–M05 |
| `struct` | named-field aggregates with layout rules | M03–M05 |
| `trait` interfaces | static (monomorphised) by default — proposal | M05/M11 |
| Classes | optional object model — **open decision**, see SYNTAX_SPEC §6 | M11+ if adopted |
| Generics | compile-time generics, monomorphisation proposed | M11 |
| Pointers/references | explicit, lifetime-checked (MEMORY_MODEL) | M08 |
| Ownership + borrowing | move semantics, RAII cleanup, no GC | M08 |
| Errors | `Result`/`Option` (ERROR_HANDLING.md) | M05 |
| Types | signed/unsigned ints, floats, bool, char, string, arrays, slices, tuples, struct/enum, function types | M05 |
| Concurrency | threads/tasks/channels over the runtime | M12 |
| Modules/packages | native modules + `dotlk.toml`, package manager | M14 |
| Compile-time evaluation | `const` evaluation, table generation | M05+ |
| SIMD | explicit vector types/ops over LLVM intrinsics | M11/M18 via backend |
| FFI | C ABI interoperability (ABI_SPEC.md) | M13 |

## 4. Non-goals (explicit)

DOTLK does not promise to replace C++ wholesale at 1.0; it promises a
production-quality compiler, then a standard library, then an
ecosystem. The first release proves the compiler on Windows/Linux
x86-64. DOTLK Audio/Game/OS/Graphics/Studio/Compute are separate
post-1.0 programmes built *in* DOTLK (blueprint §13), not bundled
promises of the 1.0 compiler.

## 5. Versioning tracks (blueprint §8 requirement)

Tracked independently, released together only at milestone gates:
(1) language specification, (2) compiler implementation,
(3) runtime ABI, (4) standard-library API. See COMPATIBILITY_POLICY.md.

## 6. What is implemented at M00 (verified)

- `dotlk check` lexically validates `.dotlk` files (tokens, literals,
  comments, spans, diagnostics). It does **not** parse yet — saying
  "lexical check passed" is the honest M00 claim.
- `dotlk new <name>` scaffolds `dotlk.toml` + `main.dotlk`.
- Everything in §3 beyond lexing is proposal until its milestone.
