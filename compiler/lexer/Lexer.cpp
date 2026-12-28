#include "lexer/Lexer.hpp"

#include <charconv>
#include <string>
#include <system_error>

namespace dotlk {

const char* tokenKindName(TokenKind kind) {
  switch (kind) {
  case TokenKind::EndOfFile:
    return "EndOfFile";
  case TokenKind::Identifier:
    return "Identifier";
  case TokenKind::IntegerLiteral:
    return "IntegerLiteral";
  case TokenKind::FloatLiteral:
    return "FloatLiteral";
  case TokenKind::StringLiteral:
    return "StringLiteral";
  case TokenKind::BoolLiteral:
    return "BoolLiteral";
  case TokenKind::Module:
    return "Module";
  case TokenKind::Fn:
    return "Fn";
  case TokenKind::Let:
    return "Let";
  case TokenKind::Var:
    return "Var";
  case TokenKind::Const:
    return "Const";
  case TokenKind::Struct:
    return "Struct";
  case TokenKind::Trait:
    return "Trait";
  case TokenKind::Enum:
    return "Enum";
  case TokenKind::Impl:
    return "Impl";
  case TokenKind::Return:
    return "Return";
  case TokenKind::If:
    return "If";
  case TokenKind::Else:
    return "Else";
  case TokenKind::While:
    return "While";
  case TokenKind::For:
    return "For";
  case TokenKind::Loop:
    return "Loop";
  case TokenKind::Break:
    return "Break";
  case TokenKind::Continue:
    return "Continue";
  case TokenKind::Pub:
    return "Pub";
  case TokenKind::Unsafe:
    return "Unsafe";
  case TokenKind::LeftParen:
    return "LeftParen";
  case TokenKind::RightParen:
    return "RightParen";
  case TokenKind::LeftBrace:
    return "LeftBrace";
  case TokenKind::RightBrace:
    return "RightBrace";
  case TokenKind::LeftBracket:
    return "LeftBracket";
  case TokenKind::RightBracket:
    return "RightBracket";
  case TokenKind::Comma:
    return "Comma";
  case TokenKind::Semicolon:
    return "Semicolon";
  case TokenKind::Colon:
    return "Colon";
  case TokenKind::ColonColon:
    return "ColonColon";
  case TokenKind::Dot:
    return "Dot";
  case TokenKind::Question:
    return "Question";
  case TokenKind::Assign:
    return "Assign";
  case TokenKind::EqualEqual:
    return "EqualEqual";
  case TokenKind::BangEqual:
    return "BangEqual";
  case TokenKind::Less:
    return "Less";
  case TokenKind::LessEqual:
    return "LessEqual";
  case TokenKind::Greater:
    return "Greater";
  case TokenKind::GreaterEqual:
    return "GreaterEqual";
  case TokenKind::Plus:
    return "Plus";
  case TokenKind::Minus:
    return "Minus";
  case TokenKind::Star:
    return "Star";
  case TokenKind::Slash:
    return "Slash";
  case TokenKind::Percent:
    return "Percent";
  case TokenKind::Bang:
    return "Bang";
  case TokenKind::AmpAmp:
    return "AmpAmp";
  case TokenKind::PipePipe:
    return "PipePipe";
  case TokenKind::Arrow:
    return "Arrow";
  case TokenKind::FatArrow:
    return "FatArrow";
  }
  return "UnknownToken";
}

namespace {

bool isIdentStart(char c) {
  return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}
bool isIdentPart(char c) {
  return isIdentStart(c) || (c >= '0' && c <= '9');
}
bool isDigit(char c) {
  return c >= '0' && c <= '9';
}

bool keywordKind(const std::string& text, TokenKind& out) {
  struct Entry {
    const char* text;
    TokenKind kind;
  };
  static const Entry kKeywords[] = {
      {"module", TokenKind::Module},
      {"fn", TokenKind::Fn},
      {"let", TokenKind::Let},
      {"var", TokenKind::Var},
      {"const", TokenKind::Const},
      {"struct", TokenKind::Struct},
      {"trait", TokenKind::Trait},
      {"enum", TokenKind::Enum},
      {"impl", TokenKind::Impl},
      {"return", TokenKind::Return},
      {"if", TokenKind::If},
      {"else", TokenKind::Else},
      {"while", TokenKind::While},
      {"for", TokenKind::For},
      {"loop", TokenKind::Loop},
      {"break", TokenKind::Break},
      {"continue", TokenKind::Continue},
      {"pub", TokenKind::Pub},
      {"unsafe", TokenKind::Unsafe},
  };
  for (const Entry& entry : kKeywords) {
    if (text == entry.text) {
      out = entry.kind;
      return true;
    }
  }
  return false;
}

} // namespace

char Lexer::advance() {
  const char c = source_[pos_++];
  if (c == '\n') {
    ++line_;
    column_ = 1;
  } else {
    ++column_;
  }
  return c;
}

Token Lexer::makeToken(TokenKind kind, std::size_t offset, int line, int column) const {
  Token token;
  token.kind = kind;
  token.lexeme = std::string(source_.substr(offset, pos_ - offset));
  token.span = spanFrom(offset, line, column);
  return token;
}

void Lexer::skipTrivia() {
  while (!atEnd()) {
    const char c = peek();
    if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
      advance();
      continue;
    }
    if (c == '/' && peekNext() == '/') {
      while (!atEnd() && peek() != '\n') {
        advance();
      }
      continue;
    }
    if (c == '/' && peekNext() == '*') {
      const std::size_t offset = pos_;
      const int line = line_;
      const int column = column_;
      advance();
      advance();
      bool closed = false;
      while (!atEnd()) {
        if (peek() == '*' && peekNext() == '/') {
          advance();
          advance();
          closed = true;
          break;
        }
        advance();
      }
      if (!closed) {
        diagnostics_.error(spanFrom(offset, line, column), "unterminated block comment");
      }
      continue;
    }
    break;
  }
}

Token Lexer::lexWord(std::size_t offset, int line, int column) {
  while (!atEnd() && isIdentPart(peek())) {
    advance();
  }
  Token token = makeToken(TokenKind::Identifier, offset, line, column);
  if (token.lexeme == "true" || token.lexeme == "false") {
    token.kind = TokenKind::BoolLiteral;
    token.boolValue = (token.lexeme == "true");
  } else {
    TokenKind keyword = TokenKind::Identifier;
    if (keywordKind(token.lexeme, keyword)) {
      token.kind = keyword;
    }
  }
  return token;
}

Token Lexer::lexNumber(std::size_t offset, int line, int column) {
  while (!atEnd() && (isDigit(peek()) || peek() == '_')) {
    advance();
  }
  bool isFloat = false;
  if (peek() == '.' && isDigit(peekNext())) {
    isFloat = true;
    advance();
    while (!atEnd() && (isDigit(peek()) || peek() == '_')) {
      advance();
    }
  }
  if (peek() == 'e' || peek() == 'E') {
    const std::size_t savedPos = pos_;
    const int savedColumn = column_;
    advance();
    if (peek() == '+' || peek() == '-') {
      advance();
    }
    if (isDigit(peek())) {
      isFloat = true;
      while (!atEnd() && (isDigit(peek()) || peek() == '_')) {
        advance();
      }
    } else {
      pos_ = savedPos;
      column_ = savedColumn;
    }
  }
  Token token = makeToken(isFloat ? TokenKind::FloatLiteral : TokenKind::IntegerLiteral, offset,
                          line, column);
  std::string cleaned;
  for (char c : token.lexeme) {
    if (c != '_') {
      cleaned.push_back(c);
    }
  }
  if (isFloat) {
    double value = 0.0;
    const char* first = cleaned.data();
    const char* last = cleaned.data() + cleaned.size();
    const auto result = std::from_chars(first, last, value);
    if (result.ec != std::errc() || result.ptr != last) {
      diagnostics_.error(token.span, "invalid floating-point literal");
    } else {
      token.floatValue = value;
    }
  } else {
    long long value = 0;
    const char* first = cleaned.data();
    const char* last = cleaned.data() + cleaned.size();
    const auto result = std::from_chars(first, last, value);
    if (result.ec != std::errc() || result.ptr != last) {
      diagnostics_.error(token.span, "integer literal is out of range");
    } else {
      token.integerValue = value;
    }
  }
  return token;
}

Token Lexer::lexString(std::size_t offset, int line, int column) {
  advance(); // opening quote
  std::string value;
  while (!atEnd()) {
    const char c = peek();
    if (c == '\n') {
      break;
    }
    if (c == '"') {
      advance();
      Token token = makeToken(TokenKind::StringLiteral, offset, line, column);
      token.stringValue = value;
      return token;
    }
    if (c == '\\') {
      advance();
      if (atEnd()) {
        break;
      }
      const char esc = advance();
      switch (esc) {
      case 'n':
        value.push_back('\n');
        break;
      case 't':
        value.push_back('\t');
        break;
      case 'r':
        value.push_back('\r');
        break;
      case '\\':
        value.push_back('\\');
        break;
      case '"':
        value.push_back('"');
        break;
      case '0':
        value.push_back('\0');
        break;
      default: {
        const SourceSpan escSpan{offset, 1, line, column};
        diagnostics_.error(escSpan, std::string("unknown escape sequence '\\") + esc + "'");
        value.push_back(esc);
        break;
      }
      }
      continue;
    }
    value.push_back(advance());
  }
  Token token = makeToken(TokenKind::StringLiteral, offset, line, column);
  token.stringValue = value;
  Diagnostic diag = makeError(spanFrom(offset, line, column), "unterminated string literal");
  diag.hint = "close the string with a double quote on the same line";
  diagnostics_.push(std::move(diag));
  return token;
}

LexResult Lexer::tokenize() {
  std::vector<Token> tokens;
  while (true) {
    skipTrivia();
    const std::size_t offset = pos_;
    const int line = line_;
    const int column = column_;
    if (atEnd()) {
      tokens.push_back(makeToken(TokenKind::EndOfFile, offset, line, column));
      break;
    }
    const char c = peek();
    Token token;
    bool skip = false;
    switch (c) {
    case '(':
      advance();
      token = makeToken(TokenKind::LeftParen, offset, line, column);
      break;
    case ')':
      advance();
      token = makeToken(TokenKind::RightParen, offset, line, column);
      break;
    case '{':
      advance();
      token = makeToken(TokenKind::LeftBrace, offset, line, column);
      break;
    case '}':
      advance();
      token = makeToken(TokenKind::RightBrace, offset, line, column);
      break;
    case '[':
      advance();
      token = makeToken(TokenKind::LeftBracket, offset, line, column);
      break;
    case ']':
      advance();
      token = makeToken(TokenKind::RightBracket, offset, line, column);
      break;
    case ',':
      advance();
      token = makeToken(TokenKind::Comma, offset, line, column);
      break;
    case ';':
      advance();
      token = makeToken(TokenKind::Semicolon, offset, line, column);
      break;
    case ':':
      advance();
      if (peek() == ':') {
        advance();
        token = makeToken(TokenKind::ColonColon, offset, line, column);
      } else {
        token = makeToken(TokenKind::Colon, offset, line, column);
      }
      break;
    case '.':
      advance();
      token = makeToken(TokenKind::Dot, offset, line, column);
      break;
    case '?':
      advance();
      token = makeToken(TokenKind::Question, offset, line, column);
      break;
    case '+':
      advance();
      token = makeToken(TokenKind::Plus, offset, line, column);
      break;
    case '*':
      advance();
      token = makeToken(TokenKind::Star, offset, line, column);
      break;
    case '%':
      advance();
      token = makeToken(TokenKind::Percent, offset, line, column);
      break;
    case '/':
      advance();
      token = makeToken(TokenKind::Slash, offset, line, column);
      break;
    case '-':
      advance();
      if (peek() == '>') {
        advance();
        token = makeToken(TokenKind::Arrow, offset, line, column);
      } else {
        token = makeToken(TokenKind::Minus, offset, line, column);
      }
      break;
    case '=':
      advance();
      if (peek() == '=') {
        advance();
        token = makeToken(TokenKind::EqualEqual, offset, line, column);
      } else if (peek() == '>') {
        advance();
        token = makeToken(TokenKind::FatArrow, offset, line, column);
      } else {
        token = makeToken(TokenKind::Assign, offset, line, column);
      }
      break;
    case '!':
      advance();
      if (peek() == '=') {
        advance();
        token = makeToken(TokenKind::BangEqual, offset, line, column);
      } else {
        token = makeToken(TokenKind::Bang, offset, line, column);
      }
      break;
    case '<':
      advance();
      if (peek() == '=') {
        advance();
        token = makeToken(TokenKind::LessEqual, offset, line, column);
      } else {
        token = makeToken(TokenKind::Less, offset, line, column);
      }
      break;
    case '>':
      advance();
      if (peek() == '=') {
        advance();
        token = makeToken(TokenKind::GreaterEqual, offset, line, column);
      } else {
        token = makeToken(TokenKind::Greater, offset, line, column);
      }
      break;
    case '&':
      advance();
      if (peek() == '&') {
        advance();
      } else {
        Diagnostic diag =
            makeError(spanFrom(offset, line, column),
                      "single '&' is not an operator in DOTLK; use '&&' for logical and");
        diag.hint = "references/pointers use DOTLK ownership syntax (see MEMORY_MODEL.md)";
        diagnostics_.push(std::move(diag));
      }
      token = makeToken(TokenKind::AmpAmp, offset, line, column);
      break;
    case '|':
      advance();
      if (peek() == '|') {
        advance();
      } else {
        diagnostics_.error(spanFrom(offset, line, column),
                           "single '|' is not an operator in DOTLK; use '||' for logical or");
      }
      token = makeToken(TokenKind::PipePipe, offset, line, column);
      break;
    case '"':
      token = lexString(offset, line, column);
      break;
    default:
      if (isIdentStart(c)) {
        token = lexWord(offset, line, column);
      } else if (isDigit(c)) {
        token = lexNumber(offset, line, column);
      } else {
        advance();
        Diagnostic diag = makeError(spanFrom(offset, line, column),
                                    std::string("unexpected character '") + c + "'");
        diag.hint = "only DOTLK punctuation, letters and digits are allowed here";
        diagnostics_.push(std::move(diag));
        skip = true;
      }
      break;
    }
    if (!skip) {
      tokens.push_back(std::move(token));
    }
  }
  return LexResult{std::move(tokens), std::move(diagnostics_)};
}

LexResult lex(std::string_view source) {
  return Lexer(source).tokenize();
}

} // namespace dotlk
