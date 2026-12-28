# DOTLK Module System (draft)

- **Status:** Draft for M01 (names/packages) and M14 (resolver).
  The `module <name>;` declaration is lexed today; imports are M02+.

## 1. Modules and files

- One module declaration per file, first non-comment token:
  `module dotted.name;` (proposal: dotted segments are identifiers).
- File extension `.dotlk` (proposed). Module `a.b` ⟷ path `a/b.dotlk`
  under a package/module root (proposal; exact mapping M02/M14).
- The module name in the file must match its path (compiler error
  otherwise) — no anonymous files in packaged code. Standalone
  `dotlk check file.dotlk` (M00) allows a free-standing file whose
  module name is taken from its declaration only.

## 2. Imports and visibility

Proposal (freeze at M01 with SYNTAX_SPEC §6):

```rust
import std.io;
import std.collections.vec;

pub fn main() -> i32 { ... }
```

- `pub` items are visible to importers; non-`pub` items are
  module-private (lexical `pub` keyword exists).
- Importing a name brings it into scope unqualified; qualified paths
  (`io::print` with `::` — token exists) always work.
- Circular imports: allowed for declarations, with a defined
  initialization order (no cyclic `const` evaluation — proposal,
  M05 const-eval rules apply).

## 3. Packages and the manifest

`dotlk.toml` (seed created by `dotlk new` today):

```toml
[package]
name = "myapp"
version = "0.1.0"

[bin]
main = "main.dotlk"
```

Packages contain modules + `std` dependency declaration (proposal:
`[dependencies]` section added by M14 with the lockfile format).
Version constraints, registry protocol and lockfile format are the
M14 design deliverables (package-manager engineering); nothing is
downloaded or executed at manifest-parse time in any milestone.

## 4. The standard library namespace

`std.*` is reserved: user packages may not declare a top-level
`std` module. std submodules follow the §4.2 blueprint layout
(core, memory, collections, strings, math, filesystem, networking,
concurrency, synchronization, process, system, time, io, crypto,
testing, multimedia) with multimedia kept separate/stable (M19).

## 5. Open decisions

Import syntax final form · glob imports (proposal: forbidden) ·
module privacy vs file privacy · prelude contents (what is implicitly
in scope: proposal — almost nothing beyond core types) ·
binary/library crate split in one package · test-module conventions.
