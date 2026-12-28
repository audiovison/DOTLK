# DOTLK ABI Specification (draft)

- **Status:** Draft for M01 (FFI surface) / M09 (runtime ABI) / M13
  (C interoperability). Platform calling conventions are adopted, not
  reinvented (§2).

## 1. Two ABIs, kept separate

| ABI | Boundary | Governs |
| --- | --- | --- |
| FFI/C ABI | DOTLK ↔ C/C++/OS APIs | M13 |
| Runtime ABI | DOTLK code ↔ DOTLK runtime/stdlib internal calls | M09 |

Changing the runtime ABI bumps its own version track
(COMPATIBILITY_POLICY §3); a DOTLK binary is only guaranteed against
the runtime ABI it was compiled with.

## 2. Platform calling conventions (adopted)

- Windows x86-64: Microsoft x64 (shadow space, no red zone).
- Linux x86-64: System V AMD64.
- macOS x86-64: SysV-derived Darwin variant; ARM64: AAPCS64/Darwin PCS.
DOTLK `extern "C"`-equivalent functions (syntax proposal:
`pub extern fn`, confirm at freeze) follow the host platform
convention exactly. Variadic functions are FFI-only and `unsafe`.

## 3. Data layout rules (proposal)

- `struct` layout: declaration order, natural alignment per field,
  tail padding to the strictest alignment — **stable layout** for
  `repr`-equivalent structs once frozen (attribute name open).
- Packed layout only via explicit proposal (M13 review) and only in
  `unsafe`/FFI contexts; packed field access must not create
  unaligned references in safe code.
- `enum` layout: tagged union; discriminant width is implementation
  defined *until* an FFI enum form is specified (M13 open item).
- Tuples/arrays: arrays are contiguous `[T; N]`; slices are
  `(ptr, len)` fat pointers; `string` is `(ptr, len)` UTF-8 bytes,
  **not** NUL-terminated (C interop converts explicitly).

## 4. Ownership across FFI

DOTLK values handed to C are borrowed for the call duration unless
an API explicitly transfers ownership; every transfer must state who
frees, with what allocator. Pointers into DOTLK stack frames must
never escape to C. Callbacks from C into DOTLK run on the calling
thread under the DOTLK runtime rules for that thread kind (M09/M13).

## 5. Exceptions, panics, signals

DOTLK code never throws C++/SEH exceptions across the FFI boundary.
A trap (internal invariant failure) inside an FFI-called DOTLK
function aborts the process with a diagnostic (debug) — hosts must
not call DOTLK callbacks expecting recoverability. C++ implementation
exceptions inside the *compiler itself* are caught at driver/plugin
boundaries (compiler robustness, not language semantics).

## 6. Name mangling / symbol visibility

DOTLK-internal symbols may be mangled freely (private ABI).
`pub extern` symbols exported to C use the declared name verbatim
(no mangling) — that is their public FFI contract. Runtime symbols
carry a versioned prefix once the runtime ABI freezes (M09).

## 7. Open decisions

Enum FFI layout · complex/float return classes on each platform
(should follow platform ABI exactly; test vectors in M13) ·
`extern` block syntax · callback trampolines for closures ·
static-vs-dynamic runtime linking per platform (M09/M17).
