#pragma once

// DOTLK token vocabulary (M00 foundation; the full grammar is frozen
// at the M01 specification review — see docs/specification/SYNTAX_SPEC.md).
// Keywords below are reserved words of the proposed grammar. The lexer
// recognises them today; the parser (M02) decides how each is used.

#include <cstddef>
#include <string>

#include "diagnostics/Diagnostic.hpp"

namespace dotlk {

enum class TokenKind {
  EndOfFile,
  Identifier,
  IntegerLiteral,
  FloatLiteral,
  StringLiteral,
  BoolLiteral,
  // Keywords
  Module,
  Fn,
  Let,
  Var,
  Const,
  Struct,
  Trait,
  Enum,
  Impl,
  Return,
  If,
  Else,
  While,
  For,
  Loop,
  Break,
  Continue,
  Pub,
  Unsafe,
  // Punctuation and operators
  LeftParen,
  RightParen,
  LeftBrace,
  RightBrace,
  LeftBracket,
  RightBracket,
  Comma,
  Semicolon,
  Colon,
  ColonColon,
  Dot,
  Question,
  Assign,
  EqualEqual,
  BangEqual,
  Less,
  LessEqual,
  Greater,
  GreaterEqual,
  Plus,
  Minus,
  Star,
  Slash,
  Percent,
  Bang,
  AmpAmp,
  PipePipe,
  Arrow,
  FatArrow,
};

struct Token {
  TokenKind kind = TokenKind::EndOfFile;
  std::string lexeme;         // exact source text of the token
  SourceSpan span;            // byte span + 1-based start line/column
  long long integerValue = 0; // valid for IntegerLiteral
  double floatValue = 0.0;    // valid for FloatLiteral
  bool boolValue = false;     // valid for BoolLiteral
  std::string stringValue;    // decoded value for StringLiteral

  [[nodiscard]] bool isEof() const { return kind == TokenKind::EndOfFile; }
};

// Stable human-readable name (used by tests and `dotlk check` output).
const char* tokenKindName(TokenKind kind);

} // namespace dotlk
