#pragma once

// LLVM backend placeholder (milestone M06).
//
// M00 policy (ADR-0003 in docs/architecture/): the DOTLK frontend
// (lexer/parser/semantic/types/HIR/MIR) must not depend on LLVM
// headers or types. Only this codegen module may link LLVM, and only
// when the DOTLK_WITH_LLVM CMake option is enabled and a pinned LLVM
// version is found. Until M06 there is no code generation at all;
// this header exists so the build structure and the dependency rule
// are in place from day one.

namespace dotlk {

// True only when the build was configured with DOTLK_WITH_LLVM=ON and
// LLVM was found. This says nothing about code generation working --
// that claim belongs to M06/M07 evidence, not to this flag.
inline bool llvmSupportCompiledIn() {
#ifdef DOTLK_WITH_LLVM
  return true;
#else
  return false;
#endif
}

} // namespace dotlk
