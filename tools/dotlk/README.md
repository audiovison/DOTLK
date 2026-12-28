# tools/dotlk

The installed `dotlk` binary is built from `compiler/driver/main.cpp`
(CMake target `dotlk`). This directory is the blueprint's packaging
home for the driver (release layout, shell completions, man pages) and
gains content with the M14–M16 ecosystem milestones. The mapping
compiler/driver → tools/dotlk is recorded in
`docs/audit/02-technical-architecture.md`, so the blueprint tree and
the M00 build tree stay reconciled instead of duplicated.
