# DOTLK Type System (draft)

- **Status:** Draft for M01/M05. Nothing here is type-checked by any
  implementation yet (the M00 lexer only tokenises).

## 1. Principles

Static, strong typing. No implicit numeric widening. Inference only
where the expected type is determined locally (bindings with
initializers, literal contexts, return positions) — never
“guess across function boundaries” in v1.

## 2. Built-in types (proposal)

| Category | Types |
| --- | --- |
| Signed integers | `i8 i16 i32 i64 i128?` (i128 open — proposal includes it) |
| Unsigned integers | `u8 u16 u32 u64 u128?`, `usize`/`isize` for sizes/offsets |
| Floats | `f32 f64` (IEEE-754; operations follow IEEE, no fast-math by default) |
| Other scalars | `bool`, `char` (Unicode scalar) |
| Text | `string` (UTF-8; ownership model in MEMORY_MODEL) |
| Aggregates | arrays `[T; N]`, slices `[T]` (fat pointer), tuples `(A, B, …)`, unit `()` |
| Named | `struct`, `enum`, `trait` objects only if explicitly boxed (M11 review) |
| Control | `Result<T, E>`, `Option<T>` (ERROR_HANDLING.md) |

Literal typing: integer literals default to `i32`, floats to `f64`
when unconstrained (proposal — confirm at freeze, it affects examples:
`440.0` in audio contexts is `f64` unless annotated `f32`).

## 3. References, pointers, function types

- `&T` shared reference, `&mut T` mutable reference — lifetime-checked.
- Raw pointers `*T` / `*mut T` — only inside `unsafe` (MEMORY_MODEL).
- Function types `fn(A, B) -> C` as values; calling conventions for
  function pointers are the platform ABI (ABI_SPEC).
- Closures capture by reference/move per ownership rules (M04/M08).

## 4. Generics and traits (proposal for M11, designed in M05)

Compile-time generics with monomorphisation; `trait` bounds written
after parameters (`fn sort<T: Ord>(...)` — syntax open, SYNTAX_SPEC §6).
No dynamic dispatch in v1 except through explicit `dyn`-like proposal
if the M01 review adopts it (currently: not adopted).

## 5. Conversions and operators

Explicit `as`-style casts only (proposal keyword `as`); no implicit
conversions between int/float/bool/string. Integer overflow in debug
builds traps (checked); release behaviour must be *specified*, not
accidental — default proposal: wrapping only via explicit intrinsics
`wrapping_add` etc. in std, arithmetic traps on overflow. Operator
semantics per type are fixed by the spec, not by overloading, except
trait-defined operators if §6.7 of SYNTAX_SPEC is adopted.

## 6. Null/absence

There is no null reference. Absence is `Option`. Raw pointers may be
null only as FFI interop values inside `unsafe`, never as safe DOTLK
references.

## 7. Open decisions

i128/u128 inclusion · char/String internal representation guarantees ·
array length expression rules (const-eval) · enum discriminant typing ·
trait coherence/orphan rules · variance of references/generics ·
unsized types beyond slices · `never`/diverging type `!` adoption.
