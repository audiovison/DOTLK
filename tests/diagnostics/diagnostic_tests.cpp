// Diagnostic rendering tests (Catch2; main() comes from lexer_tests.cpp).
#include "catch_amalgamated.hpp"

#include "diagnostics/Diagnostic.hpp"
#include "lexer/Lexer.hpp"

using namespace dotlk;

TEST_CASE("unterminated string renders with caret", "[diagnostics]") {
  const std::string source = "let s = \"oops;";
  const LexResult result = lex(source);
  REQUIRE_FALSE(result.diagnostics.all().empty());
  const std::string rendered = renderDiagnostic(result.diagnostics.all().front(), source);
  CHECK(rendered.find("error: unterminated string literal") != std::string::npos);
  CHECK(rendered.find("--> 1:9") != std::string::npos);
  CHECK(rendered.find('^') != std::string::npos);
  CHECK(rendered.find("hint:") != std::string::npos);
}

TEST_CASE("diagnostic bag tracks errors", "[diagnostics]") {
  DiagnosticBag bag;
  CHECK_FALSE(bag.hasErrors());
  CHECK(bag.empty());
  bag.error(SourceSpan{0, 1, 1, 1}, "boom");
  CHECK(bag.hasErrors());
  CHECK(bag.size() == 1);
}
