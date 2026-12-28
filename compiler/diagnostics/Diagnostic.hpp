#pragma once

// DOTLK compiler diagnostics (milestone M03 owns the full AST-era
// diagnostic engine; this header is the M00 foundation shape that the
// lexer prototype, the driver and later stages will all share).
//
// A diagnostic is data, not a formatted string built deep inside a
// compiler stage, so the CLI, the future language server (M15) and
// the test suites render/highlight it identically.

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace dotlk {

struct SourceSpan {
  std::size_t offset = 0; // byte offset of the first character
  std::size_t length = 0; // span length in bytes (may be 0 at EOF)
  int line = 1;           // 1-based line of the first character
  int column = 1;         // 1-based column of the first character
};

enum class Severity { Error, Warning, Note };

inline const char* severityName(Severity severity) {
  switch (severity) {
  case Severity::Error:
    return "error";
  case Severity::Warning:
    return "warning";
  case Severity::Note:
    return "note";
  }
  return "note";
}

struct Diagnostic {
  Severity severity = Severity::Error;
  std::string message;
  std::optional<SourceSpan> span;
  std::optional<std::string> hint;
};

inline Diagnostic makeError(SourceSpan span, std::string message) {
  return Diagnostic{Severity::Error, std::move(message), span, std::nullopt};
}

// Renders e.g.:
//   error: unterminated string literal
//     --> 1:14
//      |
//    1 | let s = "oops;
//      |              ^^^^^
// Never panics on out-of-range input; worst case it renders the bare line.
inline std::string renderDiagnostic(const Diagnostic& diagnostic, std::string_view source) {
  std::string out = std::string(severityName(diagnostic.severity)) + ": " + diagnostic.message;
  if (diagnostic.span.has_value()) {
    const SourceSpan span = *diagnostic.span;
    // Extract the source line the span starts on.
    std::string_view lineText;
    int currentLine = 1;
    std::size_t lineStart = 0;
    while (lineStart <= source.size()) {
      const std::size_t newline = source.find('\n', lineStart);
      const std::size_t lineEnd = (newline == std::string_view::npos) ? source.size() : newline;
      if (currentLine == span.line) {
        lineText = source.substr(lineStart, lineEnd - lineStart);
        break;
      }
      if (newline == std::string_view::npos) {
        break;
      }
      lineStart = newline + 1;
      ++currentLine;
    }
    const std::size_t carets = span.length == 0 ? 1 : span.length;
    const std::size_t padding = span.column > 0 ? static_cast<std::size_t>(span.column - 1) : 0;
    out += "\n  --> " + std::to_string(span.line) + ":" + std::to_string(span.column);
    out += "\n   |";
    out += "\n" + std::to_string(span.line) + " | " + std::string(lineText);
    out += "\n   | " + std::string(padding, ' ') + std::string(carets, '^');
  }
  if (diagnostic.hint.has_value()) {
    out += "\n  = hint: " + *diagnostic.hint;
  }
  return out;
}

class DiagnosticBag {
public:
  void push(Diagnostic diagnostic) { diagnostics_.push_back(std::move(diagnostic)); }

  void error(SourceSpan span, std::string message) { push(makeError(span, std::move(message))); }

  void warning(SourceSpan span, std::string message) {
    push(Diagnostic{Severity::Warning, std::move(message), span, std::nullopt});
  }

  [[nodiscard]] bool hasErrors() const {
    for (const Diagnostic& d : diagnostics_) {
      if (d.severity == Severity::Error) {
        return true;
      }
    }
    return false;
  }

  [[nodiscard]] bool empty() const { return diagnostics_.empty(); }
  [[nodiscard]] std::size_t size() const { return diagnostics_.size(); }
  [[nodiscard]] const std::vector<Diagnostic>& all() const { return diagnostics_; }

private:
  std::vector<Diagnostic> diagnostics_;
};

} // namespace dotlk
