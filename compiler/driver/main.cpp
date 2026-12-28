// dotlk -- the DOTLK compiler driver (M00 skeleton).
//
// Implemented for real in M00: --help/--version, `check` (lexical
// check with diagnostics) and `new` (project scaffolding).
// `build`/`run` need the LLVM backend (M06/M07); `add` (M14),
// `fmt`/`doc` (M15) and `debug` (M16) arrive with the ecosystem
// milestones. Those commands say so plainly instead of pretending.

#include <array>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

#include "codegen/LlvmBackend.hpp"
#include "lexer/Lexer.hpp"

namespace {

const char* kUsage = R"HELP(DOTLK - Build Anything. Run Everywhere. (dotlk driver, M00 skeleton)

Usage: dotlk <command> [arguments]

Commands:
  check <file.dotlk>    Lexical check: tokenize a source file and print diagnostics (parser arrives in M02)
  new <name>            Create a new DOTLK project (dotlk.toml + main.dotlk)
  build <file.dotlk>    Planned for M06/M07 (LLVM backend producing a native executable)
  run <file.dotlk>      Planned for M07 (build, then execute the native binary)
  test                  Planned for M14+ (package/ecosystem test runner)
  fmt                   Planned for M15 (formatter)
  add <package>         Planned for M14 (package manager)
  doc                   Planned for M15 (documentation generator)
  debug                 Planned for M16 (debugger)

Options:
  --help, -h            Show this help
  --version, -V         Show the dotlk version

Exit codes: 0 = success, 1 = source diagnostics or not-yet-implemented stage,
            2 = usage or I/O error)HELP";

bool readFile(const std::string& path, std::string& out) {
  std::ifstream in(path, std::ios::binary);
  if (!in) {
    return false;
  }
  std::ostringstream buffer;
  buffer << in.rdbuf();
  out = buffer.str();
  return true;
}

int checkFile(const std::string& path) {
  std::string source;
  if (!readFile(path, source)) {
    std::cerr << "error: cannot read '" << path << "'\n";
    return 2;
  }
  const dotlk::LexResult result = dotlk::lex(source);
  for (const dotlk::Diagnostic& diagnostic : result.diagnostics.all()) {
    std::cerr << dotlk::renderDiagnostic(diagnostic, source) << '\n';
  }
  if (result.diagnostics.hasErrors()) {
    return 1;
  }
  std::size_t tokenCount = 0;
  for (const dotlk::Token& token : result.tokens) {
    if (!token.isEof()) {
      ++tokenCount;
    }
  }
  std::cout << "ok: " << path << " lexical check passed (" << tokenCount
            << " tokens; parser arrives in M02)\n";
  return 0;
}

bool isIdentStartChar(char c) {
  return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}
bool isIdentPartChar(char c) {
  return isIdentStartChar(c) || (c >= '0' && c <= '9');
}

bool validProjectName(std::string_view name) {
  if (name.empty() || !isIdentStartChar(name.front())) {
    return false;
  }
  for (char c : name) {
    if (!isIdentPartChar(c)) {
      return false;
    }
  }
  static constexpr std::array<std::string_view, 6> kReserved = {"fn",    "let",    "var",
                                                                "const", "module", "struct"};
  for (std::string_view word : kReserved) {
    if (name == word) {
      return false;
    }
  }
  return true;
}

int cmdNew(const std::string* name) {
  if (name == nullptr) {
    std::cerr << "error: `new` needs a project name, e.g. `dotlk new my-project`\n";
    return 2;
  }
  if (!validProjectName(*name)) {
    std::cerr << "error: invalid project name '" << *name
              << "' (use an identifier: letters, digits and '_', not starting with a digit)\n";
    return 2;
  }
  const std::filesystem::path root(*name);
  std::error_code ec;
  if (!std::filesystem::create_directory(root, ec)) {
    std::cerr << "error: cannot create '" << *name << "' (already exists?)\n";
    return 2;
  }
  const std::string toml =
      "[package]\nname = \"" + *name + "\"\nversion = \"0.1.0\"\n\n[bin]\nmain = \"main.dotlk\"\n";
  const std::string mainSource = "module " + *name +
                                 ";\n\nfn main() -> i32 {\n"
                                 "    let message: string = \"Hello from DOTLK!\";\n"
                                 "    print(message);\n"
                                 "    return 0;\n"
                                 "}\n";
  const std::string readme = "# " + *name +
                             "\n\nA DOTLK project. Lex-check it with:\n\n"
                             "```bash\ndotlk check main.dotlk\n```\n";
  const std::array<std::pair<std::string, std::string>, 3> files = {
      {{"dotlk.toml", toml}, {"main.dotlk", mainSource}, {"README.md", readme}}};
  for (const auto& [file, contents] : files) {
    std::ofstream out(root / file, std::ios::binary);
    if (!out) {
      std::cerr << "error: cannot write '" << (root / file).string() << "'\n";
      return 2;
    }
    out << contents;
  }
  std::cout << "created '" << *name << "/' (dotlk.toml, main.dotlk, README.md)\n";
  std::cout << "next: dotlk check " << *name << "/main.dotlk\n";
  return 0;
}

int notImplemented(std::string_view command, const char* milestone) {
  std::cerr << "note: `dotlk " << command << "` is not implemented yet; it arrives in " << milestone
            << ". The M00 skeleton provides `dotlk check` (lexical) for now.\n";
  return 1;
}

} // namespace

int main(int argc, char* argv[]) {
  const std::vector<std::string> args(argv + 1, argv + argc);
  const std::string* first = args.empty() ? nullptr : &args[0];

  if (first == nullptr || *first == "--help" || *first == "-h" || *first == "help") {
    std::cout << kUsage << '\n';
    return 0;
  }
  if (*first == "--version" || *first == "-V" || *first == "version") {
    std::cout << "dotlk 0.1.0-alpha (M00 skeleton, C++20)";
    if (dotlk::llvmSupportCompiledIn()) {
      std::cout << ", LLVM support compiled in (backend not implemented until M06)";
    }
    std::cout << '\n';
    return 0;
  }
  if (*first == "check") {
    if (args.size() < 2) {
      std::cerr << "error: `check` needs a .dotlk file\n";
      return 2;
    }
    int code = 0;
    for (std::size_t i = 1; i < args.size(); ++i) {
      const int fileCode = checkFile(args[i]);
      if (code == 0 && fileCode != 0) {
        code = fileCode;
      }
    }
    return code;
  }
  if (*first == "new") {
    return cmdNew(args.size() >= 2 ? &args[1] : nullptr);
  }
  if (*first == "build" || *first == "run") {
    if (args.size() >= 2) {
      const int fileCode = checkFile(args[1]);
      if (fileCode != 0) {
        return fileCode;
      }
    }
    return notImplemented(*first, *first == "build"
                                      ? "M06/M07 (LLVM integration + native executable)"
                                      : "M07 (native executable generation)");
  }
  if (*first == "test") {
    return notImplemented("test", "M14+ (developer ecosystem)");
  }
  if (*first == "fmt") {
    return notImplemented("fmt", "M15 (developer tools)");
  }
  if (*first == "add") {
    return notImplemented("add", "M14 (package manager)");
  }
  if (*first == "doc") {
    return notImplemented("doc", "M15 (documentation generation)");
  }
  if (*first == "debug") {
    return notImplemented("debug", "M16 (debugger and profiling)");
  }

  std::cerr << "error: unknown command '" << *first << "'\n\n" << kUsage << '\n';
  return 2;
}
