// Lexer unit tests (Catch2). The parser test suite arrives in M02
// under tests/parser/; lexer tests are the M00-prototype gate.
#define CATCH_CONFIG_MAIN
#include "catch_amalgamated.hpp"

#include <vector>

#include "diagnostics/Diagnostic.hpp"
#include "lexer/Lexer.hpp"

using namespace dotlk;

namespace {

std::vector<TokenKind> kindsOf(const LexResult& result) {
  std::vector<TokenKind> kinds;
  for (const Token& token : result.tokens) {
    if (!token.isEof()) {
      kinds.push_back(token.kind);
    }
  }
  return kinds;
}

const Token* findKind(const LexResult& result, TokenKind kind) {
  for (const Token& token : result.tokens) {
    if (token.kind == kind) {
      return &token;
    }
  }
  return nullptr;
}

} // namespace

TEST_CASE("hello world example tokenizes cleanly", "[lexer]") {
  const std::string source = "module hello;\n"
                             "\n"
                             "fn main() -> i32 {\n"
                             "    let message: string = \"Hello from DOTLK!\";\n"
                             "    print(message);\n"
                             "    return 0;\n"
                             "}\n";
  const LexResult result = lex(source);
  REQUIRE_FALSE(result.diagnostics.hasErrors());
  REQUIRE(result.tokens.back().isEof());

  const std::vector<TokenKind> kinds = kindsOf(result);
  REQUIRE(kinds.size() >= 10);
  CHECK(kinds[0] == TokenKind::Module);
  CHECK(kinds[1] == TokenKind::Identifier);
  CHECK(kinds[2] == TokenKind::Semicolon);
  CHECK(kinds[3] == TokenKind::Fn);
  CHECK(kinds[4] == TokenKind::Identifier);

  const Token* arrow = findKind(result, TokenKind::Arrow);
  REQUIRE(arrow != nullptr);
  CHECK(arrow->lexeme == "->");

  const Token* stringToken = findKind(result, TokenKind::StringLiteral);
  REQUIRE(stringToken != nullptr);
  CHECK(stringToken->stringValue == "Hello from DOTLK!");
}

TEST_CASE("keywords are distinct from identifiers", "[lexer]") {
  const LexResult result = lex("fn let var const struct trait enum impl return string i32 f32");
  REQUIRE_FALSE(result.diagnostics.hasErrors());
  const std::vector<TokenKind> kinds = kindsOf(result);
  REQUIRE(kinds.size() == 12);
  CHECK(kinds[0] == TokenKind::Fn);
  CHECK(kinds[6] == TokenKind::Enum);
  CHECK(kinds[9] == TokenKind::Identifier);  // string is a type name, not a keyword
  CHECK(kinds[10] == TokenKind::Identifier); // i32
  CHECK(kinds[11] == TokenKind::Identifier); // f32
}

TEST_CASE("literals carry decoded values", "[lexer]") {
  const LexResult result = lex("42 3.5 1_000 true false \"a\\nb\"");
  REQUIRE_FALSE(result.diagnostics.hasErrors());
  const Token* integer = findKind(result, TokenKind::IntegerLiteral);
  REQUIRE(integer != nullptr);
  CHECK(integer->integerValue == 42);
  const Token* floatToken = findKind(result, TokenKind::FloatLiteral);
  REQUIRE(floatToken != nullptr);
  CHECK(floatToken->floatValue == 3.5);
  const Token* stringToken = findKind(result, TokenKind::StringLiteral);
  REQUIRE(stringToken != nullptr);
  CHECK(stringToken->stringValue == "a\nb");
}

TEST_CASE("comments are skipped", "[lexer]") {
  const LexResult result = lex("// hello\nfn /* block */ main");
  REQUIRE_FALSE(result.diagnostics.hasErrors());
  const std::vector<TokenKind> kinds = kindsOf(result);
  REQUIRE(kinds.size() == 2);
  CHECK(kinds[0] == TokenKind::Fn);
}

TEST_CASE("operators tokenize including multi-character ones", "[lexer]") {
  const LexResult result =
      lex("-> => == != <= >= && || :: ( ) { } [ ] , ; : . ? + - * / % ! = < >");
  REQUIRE_FALSE(result.diagnostics.hasErrors());
  const std::vector<TokenKind> kinds = kindsOf(result);
  CHECK(kinds.front() == TokenKind::Arrow);
  CHECK(findKind(result, TokenKind::ColonColon) != nullptr);
  CHECK(findKind(result, TokenKind::AmpAmp) != nullptr);
  CHECK(findKind(result, TokenKind::PipePipe) != nullptr);
}

TEST_CASE("unterminated string is a diagnostic, not a crash", "[lexer]") {
  const LexResult result = lex("let s = \"oops;");
  REQUIRE(result.diagnostics.hasErrors());
  REQUIRE_FALSE(result.diagnostics.all().empty());
  CHECK(result.diagnostics.all().front().message.find("unterminated string") != std::string::npos);
}

TEST_CASE("unexpected character is a diagnostic", "[lexer]") {
  const LexResult result = lex("let x = @;");
  REQUIRE(result.diagnostics.hasErrors());
  CHECK(result.diagnostics.all().front().message.find("unexpected character") != std::string::npos);
}

TEST_CASE("spans carry line and column", "[lexer]") {
  const LexResult result = lex("fn main() -> i32");
  REQUIRE_FALSE(result.diagnostics.hasErrors());
  const Token* arrow = findKind(result, TokenKind::Arrow);
  REQUIRE(arrow != nullptr);
  CHECK(arrow->span.line == 1);
  CHECK(arrow->span.column == 11);
  CHECK(arrow->span.offset == 10);
  CHECK(arrow->span.length == 2);
}

TEST_CASE("empty source yields only EOF", "[lexer]") {
  const LexResult result = lex("");
  REQUIRE_FALSE(result.diagnostics.hasErrors());
  REQUIRE(result.tokens.size() == 1);
  CHECK(result.tokens.front().isEof());
}

TEST_CASE("token kind names are stable", "[lexer]") {
  CHECK(std::string(tokenKindName(TokenKind::Arrow)) == "Arrow");
  CHECK(std::string(tokenKindName(TokenKind::StringLiteral)) == "StringLiteral");
  CHECK(std::string(tokenKindName(TokenKind::EndOfFile)) == "EndOfFile");
}
