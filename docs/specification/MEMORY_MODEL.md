# DOTLK Memory Model (draft)

- **Status:** Draft for M01 (spec) and M08 (checker + runtime). This is
  the contract the ownership checker will enforce; precision here is a
  release gate, not an aspiration (blueprint §12).

## 1. Goals

Memory safety by default at compile time · predictable costs (no GC
pauses, no hidden allocations in safe code paths the spec calls
allocation-free) · explicit low-level control inside marked `unsafe`
regions · RAII-style deterministic cleanup.

## 2. Allocation

- **Stack:** locals, arrays/inline aggregates with known frame cost.
- **Heap:** owned allocations via the runtime allocator interface;
  allocation points are visible in the API (`string` growth, `Vec`-like
  collections in std) — the spec annotates which operations may allocate.
- **Arenas:** optional arena allocators for bulk-lifetime data
  (compilers/parsers/game worlds); arena drop frees everything at once.
- Custom allocators: allocator parameterisation is an M10 stdlib
  decision; the language guarantees only that allocation failures are
  reported as `Result`/trap per ERROR_HANDLING, never silent null.

## 3. Ownership (proposal — designed with Rust-class concepts,
## independently specified)

- Each value has exactly one owner; assigning/passing by value
  *moves* ownership (the source becomes unusable).
- `Copy`-like trivial types (integers, floats, bool, char, references
  to them) copy instead of move — the exact set is a spec list (M05).
- Borrowing: `&T` shared (many, immutable through the borrow),
  `&mut T` exclusive (one, mutable). Borrow regions cannot outlive
  their owner (lifetimes, §4).
- Cleanup: owned values run their destructor (trait `Drop`-like —
  name/syntax open) deterministically at scope/owner-end, including
  on early-return paths (not on panic paths — proposal §5).

## 4. Lifetimes

Every reference carries a lifetime region the checker verifies
(region inference preferred; explicit annotations only where inference
fails — exact rule is the central M08 design decision). Dangling
references, use-after-move, double-free and data races through safe
references are compile errors under this model.

## 5. Panics, traps and cleanup

Internal invariant failures *trap* (abort with diagnostic in debug,
defined abort in release). Destructors do not run during unwinding
because DOTLK has no exception unwinding (ERROR_HANDLING §3) —
resource cleanup on trap paths is the runtime's documented
best-effort (flush/drop of *registered* resources only). This must be
stated plainly in stdlib docs for files/processes.

## 6. Pointers and unsafe

Raw pointers (`*T`, `*mut T`), pointer arithmetic (on byte/raw
pointers), `unsafe extern` blocks and intrinsics require an explicit
`unsafe { ... }` block (keyword exists in the lexer). `unsafe` makes
the *block* responsible for upholding invariants; it does not disable
bounds/type checks the compiler can still prove. FFI rules: ABI_SPEC.

## 7. Concurrency guarantees

Safe references shared across threads require the pointee to be
thread-safe (trait bound — name open, M12). `&mut` cannot alias.
Channels (M12) own their payloads; sending moves ownership.

## 8. Implementation order

M04: ownership/lifetime *vocabulary* in semantic analysis ·
M05: type rules referencing it · M08: checker + runtime allocators/arenas
+ tests in `tests/compile-fail` (each rule gets failing + passing cases).
