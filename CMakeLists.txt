# DOTLK -- Build Anything. Run Everywhere.
# M00 project foundation: C++20 compiler skeleton (lexer prototype +
# driver), Catch2 unit tests via CTest, optional LLVM (M06).
# See docs/audit/14-m00-acceptance-criteria.md for the M00 gate.
cmake_minimum_required(VERSION 3.28)

project(DOTLK
  VERSION 0.1.0
  DESCRIPTION "DOTLK programming language compiler (M00 skeleton)"
  LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(DOTLK_BUILD_TESTS "Build the DOTLK test suites (Catch2 + CTest)" ON)
option(DOTLK_WITH_LLVM "Link the LLVM backend module (milestone M06; requires a pinned LLVM install)" OFF)
option(DOTLK_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" ON)

function(dotlk_apply_warnings target)
  if(MSVC)
    target_compile_options(${target} PRIVATE /W4)
    if(DOTLK_WARNINGS_AS_ERRORS)
      target_compile_options(${target} PRIVATE /WX)
    endif()
  else()
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    if(DOTLK_WARNINGS_AS_ERRORS)
      target_compile_options(${target} PRIVATE -Werror)
    endif()
  endif()
endfunction()

# --- Frontend-independent-of-LLVM rule (ADR-0003) -------------------
# diagnostics + lexer know nothing about LLVM. Only dotlk_codegen may
# link LLVM, and only when DOTLK_WITH_LLVM=ON finds a pinned version.
add_library(dotlk_diagnostics INTERFACE)
target_include_directories(dotlk_diagnostics INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/compiler)

add_library(dotlk_lexer compiler/lexer/Lexer.cpp)
target_include_directories(dotlk_lexer PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/compiler)
target_link_libraries(dotlk_lexer PUBLIC dotlk_diagnostics)
dotlk_apply_warnings(dotlk_lexer)

add_library(dotlk_codegen INTERFACE)
target_include_directories(dotlk_codegen INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/compiler)
if(DOTLK_WITH_LLVM)
  find_package(LLVM REQUIRED CONFIG)
  message(STATUS "DOTLK: LLVM ${LLVM_PACKAGE_VERSION} found (backend code arrives in M06)")
  target_compile_definitions(dotlk_codegen INTERFACE DOTLK_WITH_LLVM=1)
  target_include_directories(dotlk_codegen INTERFACE ${LLVM_INCLUDE_DIRS})
  # M06 populates the real LLVM library list here (version-pinned).
endif()

# --- Compiler driver --------------------------------------------------
add_executable(dotlk compiler/driver/main.cpp)
target_link_libraries(dotlk PRIVATE dotlk_lexer dotlk_codegen)
dotlk_apply_warnings(dotlk)

install(TARGETS dotlk RUNTIME DESTINATION bin)

# --- Tests ------------------------------------------------------------
if(DOTLK_BUILD_TESTS)
  enable_testing()

  # Catch2 v3.7.1 amalgamated distribution (Boost Software License 1.0;
  # see third_party/catch2/LICENSE.txt). Vendored so M00 builds need
  # no network; replace with find_package(Catch2) when packaging.
  add_library(catch2_amalgamated STATIC third_party/catch2/catch_amalgamated.cpp)
  target_include_directories(catch2_amalgamated PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/third_party/catch2)
  set_target_properties(catch2_amalgamated PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED ON)

  add_executable(dotlk_tests
    tests/lexer/lexer_tests.cpp
    tests/diagnostics/diagnostic_tests.cpp)
  target_link_libraries(dotlk_tests PRIVATE dotlk_lexer catch2_amalgamated)
  dotlk_apply_warnings(dotlk_tests)

  add_test(NAME dotlk-unit COMMAND dotlk_tests)
  add_test(NAME dotlk-version COMMAND dotlk --version)
  add_test(NAME dotlk-check-hello
    COMMAND dotlk check ${CMAKE_CURRENT_SOURCE_DIR}/examples/hello.dotlk)
  add_test(NAME dotlk-check-vector2
    COMMAND dotlk check ${CMAKE_CURRENT_SOURCE_DIR}/examples/vector2.dotlk)
endif()
