# DOTLK Audit 05 — Memory Model Proposal

- **Status:** Proposal. The normative draft is
  `docs/specification/MEMORY_MODEL.md`; this report records the audit
  rationale, the implementation order, and the acceptance evidence so
  the model can be reviewed as engineering, not as preference.

## 1. Why this model (blueprint §2.4)

Targets: C++-class native performance and low-level hardware control
for OS/graphics/audio-class work, without a mandatory GC and without
giving up compile-time safety for the 95% of code that never needs
raw pointers. Ownership + borrowing + lifetimes give that safety;
explicit `unsafe` blocks bound the escape hatch; RAII destructors
make cleanup deterministic (files, sockets, device handles — the
systems cases DOTLK exists for).

## 2. Core rules proposed (see MEMORY_MODEL for the full text)

Move-on-pass · `&T` shared / `&mut T` exclusive borrows · lifetimes
(inference-first) · `Copy` set for trivial types · deterministic
destructor at owner end (including `?` early returns) · stack-first,
visible heap allocation · optional arenas · raw pointers/arithmetic
and FFI only inside `unsafe` · thread-safety via trait bounds (M12).

## 3. Implementation order (no big-bang)

| Step | Milestone | Evidence |
| --- | --- | --- |
| Vocabulary in spec + semantic design | M01/M04 | MEMORY_MODEL frozen decisions + ADRs |
| Type rules referencing ownership (move errors as *type* errors initially) | M05 | compile-fail corpus seed |
| Borrow/lifetime checker + allocator runtime + arenas | M08 | compile-pass/fail pairs per rule; runtime tests |
| Unsafe-pointer rules + FFI ownership contracts | M13 | FFI tests with C examples |

## 4. Acceptance criteria (per rule, M08 gate)

Every rule ships with: a compile-fail case (checker rejects with span
+ hint), a compile-pass twin (idiomatic correct code accepted), and —
for runtime-visible rules — an execution test. A rule without its
pair is not implemented, however elegant the checker code looks.

## 5. Key risks and open decisions

Lifetime annotation ergonomics (inference limits) · destructor-on-trap
semantics (specified in MEMORY_MODEL §5; stdlib must document) ·
allocator parameterisation shape (M10) · `Copy` set edge cases
(small structs? tuple of Copy?) · interaction with generics/traits
(M11) · arena + ownership interplay (arena values are borrow-checked
against arena lifetime — proposal). All are M01-freeze or M08-gate
decisions; none blocks M02/M03 frontend work.
