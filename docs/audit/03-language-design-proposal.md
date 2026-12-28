# DOTLK Audit 03 — Language Design Proposal

- **Status:** Proposal. Normative drafts live in
  `docs/specification/` (LANGUAGE_SPEC, SYNTAX_SPEC, TYPE_SYSTEM,
  MEMORY_MODEL, ABI_SPEC, ERROR_HANDLING, MODULE_SYSTEM,
  COMPATIBILITY_POLICY). This report is the audit-level summary and
  the decision log. **Syntax freezes at the M01 review, not before.**

## 1. Originality position

DOTLK is an independent language design, not a C++ wrapper and not a
renamed existing language. Its examples deliberately use a distinct
surface (`module x;`, `fn name(a: T) -> R`, `let`/`var`/`const`,
`string`/`i32` spellings, `::` paths, `trait`/`impl` vocabulary) while
compilation targets native code via the compiler's own frontend → MIR
→ LLVM pipeline. Where DOTLK adopts industry-proven *concepts*
(ownership/borrowing discipline, Result/Option, RAII), the spec
re-derives the rules for DOTLK (MEMORY_MODEL, ERROR_HANDLING) rather
than importing another language's semantics by reference — the
blueprint's stated balance: compile-time safety concepts with
low-level control, no mandatory GC.

## 2. Feature decisions (summary; owner + milestone per feature)

| Feature | Decision (proposal) | Milestone |
| --- | --- | --- |
| `let` immutable / `var` mutable / `const` compile-time | Adopt | M02–M04 |
| `fn` functions, typed, inference-local | Adopt | M02–M05 |
| `struct` + `enum` | Adopt (enum grammar in M02) | M02–M05 |
| `trait` + `impl` | Adopt static traits; syntax frozen M01 | M05/M11 |
| Classes | **Open** — blueprint says “optional object model”; default proposal: struct+trait+impl only, revisit only with a concrete use-case | M01 decision |
| Generics | Compile-time, monomorphised (proposal) | M11 (design M05) |
| Pointers | Explicit raw pointers in `unsafe`; safe `&`/`&mut` references | M08 |
| Ownership/borrowing/lifetimes | Adopt per MEMORY_MODEL | M08 (vocab M04) |
| Result/Option + `?` | Adopt types; `?` proposal pending freeze | M05 |
| Concurrency | tasks/channels over runtime threads | M12 |
| Modules | `module a.b;` + `import` + `dotlk.toml` | M02/M14 |
| Compile-time eval | `const` evaluation subset | M05+ |
| SIMD | explicit vector ops via backend intrinsics | M11/M18 |
| FFI | C ABI, `pub extern` (syntax proposal) | M13 |

## 3. Worked examples (canonical shapes)

`examples/hello.dotlk` (module + main + string) and
`examples/vector2.dotlk` (struct + function + call) are the in-repo
canonical examples. Both pass `dotlk check` (lexical) today and are
the M02 parser's first acceptance inputs — they must not be described
as runnable programs until M07 (native executable) evidence exists.

## 4. Deliberate non-features for v1

No mandatory GC · no exceptions · no implicit numeric conversions ·
no null reference (use `Option`) · no operator overloading on
built-ins · no glob imports (proposal) · no dynamic dispatch by
default · no macros in v1 (compile-time *evaluation* only).

## 5. Open decisions for M01 freeze (single list)

Classes · `impl`/trait syntax details · pattern/match syntax ·
`for` iterator protocol · generic parameter syntax · string/char
literal extensions · attribute syntax · `?` final semantics ·
i128/u128 inclusion · prelude contents · `extern` block syntax ·
lifetime annotation style (inference-first proposal).
Each needs a recorded decision (ADR or spec §) before M02 parser work
hardens around it; the M00 lexer already tokenises every keyword and
operator these decisions need, so the freeze is cheap to honour.

## 6. Risks specific to language design

Syntax churn after M02 (mitigated: freeze gate) · borrowing rules
either too weak (unsafe) or too strict (unusable) — M08 gets compile-
fail/pass corpora as the arbiter · learning-curve expectations vs
C++ (documentation duty, audit 07 dept. 20) · scope creep from
ecosystem programmes (Audio/Game/OS) into the 1.0 language (non-goal,
LANGUAGE_SPEC §4).
