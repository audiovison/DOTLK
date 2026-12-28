#pragma once

// DOTLK lexer (M02 scope; a working prototype lands with the M00
// foundation so the skeleton is testable end-to-end).
//
// Contract: lexing never throws and never panics on bad input. Every
// problem becomes a Diagnostic and lexing continues where safe. The
// returned token stream always ends with exactly one EndOfFile token.

#include <string_view>
#include <vector>

#include "diagnostics/Diagnostic.hpp"
#include "lexer/Token.hpp"

namespace dotlk {

struct LexResult {
  std::vector<Token> tokens;
  DiagnosticBag diagnostics;
};

class Lexer {
public:
  explicit Lexer(std::string_view source) : source_(source) {}

  LexResult tokenize();

private:
  std::string_view source_;
  std::size_t pos_ = 0;
  int line_ = 1;
  int column_ = 1;
  DiagnosticBag diagnostics_;

  [[nodiscard]] bool atEnd() const { return pos_ >= source_.size(); }
  [[nodiscard]] char peek() const { return atEnd() ? '\0' : source_[pos_]; }
  [[nodiscard]] char peekNext() const {
    return (pos_ + 1 >= source_.size()) ? '\0' : source_[pos_ + 1];
  }
  char advance();
  void skipTrivia();

  [[nodiscard]] SourceSpan spanFrom(std::size_t offset, int line, int column) const {
    return SourceSpan{offset, pos_ - offset, line, column};
  }
  Token makeToken(TokenKind kind, std::size_t offset, int line, int column) const;

  Token lexWord(std::size_t offset, int line, int column);
  Token lexNumber(std::size_t offset, int line, int column);
  Token lexString(std::size_t offset, int line, int column);
};

// Convenience entry point used by the driver and the tests.
LexResult lex(std::string_view source);

} // namespace dotlk
