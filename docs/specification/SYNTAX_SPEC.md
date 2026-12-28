# DOTLK Syntax Specification (draft)

- **Status:** Draft for M01 freeze. Lexical rules below match the
  implemented M00 lexer; grammar productions marked *(proposal)* are
  not yet parsed by any implementation.

## 1. Lexical structure (implemented ✅)

- Identifiers: ASCII letter or `_`, followed by letters/digits/`_`.
- Keywords (reserved): `module fn let var const struct trait enum impl
  return if else while for loop break continue pub unsafe` and the
  literals `true`/`false`. Type names (`i32`, `f32`, `string`, …) are
  ordinary identifiers at the lexical level.
- Integer literals: decimal digits with `_` separators (i64 range
  checked by the lexer; typed assignment is M05).
- Float literals: digits with `.`+digits and/or exponent (`1.5e3`).
- String literals: double-quoted, escapes `\n \t \r \\ \" \0`;
  unterminated strings and unknown escapes are diagnostics.
- Comments: `//` line and `/* */` block (unterminated block comment
  is a diagnostic).
- Operators/punctuation: `+ - * / % == != < <= > >= && || ! = -> =>
  ( ) { } [ ] , ; : :: . ?`
- Single `&` / `|` are diagnosed (suggesting `&&` / `||`) because
  DOTLK references/pointers use ownership syntax, not C-style `&`.
- Every token carries a byte span + 1-based line/column. Lexing never
  panics; bad input yields span-accurate diagnostics and continues.

## 2. Grammar (core — proposal, parser arrives M02)

```text
program      := module_decl item*
module_decl  := "module" dotted_name ";"
item         := "pub"? (fn_decl | struct_decl | trait_decl
                        | enum_decl | impl_decl | const_decl)
fn_decl      := "fn" IDENT "(" params? ")" ("->" type)? block
params       := param ("," param)*
param        := ("mut")? IDENT ":" type
struct_decl  := "struct" IDENT "{" field ("," field)* ","? "}"
field        := IDENT ":" type
block        := "{" statement* "}"
statement    := let_stmt | var_stmt | const_stmt | return_stmt
                | if_stmt | while_stmt | loop_stmt | expr_stmt
let_stmt     := "let" IDENT (":" type)? ("=" expr)? ";"
var_stmt     := "var" IDENT (":" type)? ("=" expr)? ";"
return_stmt  := "return" expr? ";"
expr         := literals | IDENT | path ("::" IDENT)*
                | field access "." IDENT | call "(" args? ")"
                | unary ("-" | "!") expr | binary expr (op expr)*
                | "(" expr ")" | block-like (if/match — proposal)
type         := IDENT ("<" type ("," type)* ">")?
                | "(" type ("," type)* ")"        // tuple (proposal)
                | "[" type ";" expr "]"           // array (proposal)
```

Binary precedence (proposal, tightest last in this list):
`||` < `&&` < `== !=` < `< <= > >=` < `+ -` < `* / %` < unary < postfix.

## 3. Statements and semicolons

Examples consistently terminate simple statements with `;`. The M02
parser implements `;` as required after declarations/assignments/
returns (proposal — confirm at freeze; no optional-semicolon
ambiguity is carried over from other languages' experiments).

## 4. Worked examples (illustrative until M02+)

`examples/hello.dotlk` and `examples/vector2.dotlk` in this repository
are the canonical syntax shapes. Both lex cleanly today; parsing the
`struct Vector2` body is M02/M03 work.

## 5. Lexer acceptance (M00 evidence)

Tokenisation of both examples, all keywords/literals/operators,
comments, spans, and failure diagnostics are covered by Catch2 suites
in `tests/lexer/` + `tests/diagnostics/` (run via CTest).

## 6. Open syntax decisions for M01 freeze

1. Classes: adopt an optional class/object model, or keep
   struct+trait+impl only? (Blueprint lists classes as “optional”.)
2. `impl` block syntax for trait implementations and inherent methods.
3. `match`/pattern syntax and exhaustiveness rules.
4. Loop/`for` iterator protocol syntax (needs type-system design).
5. String/char literal rules (raw strings? byte strings?).
6. Attribute/annotation syntax (`@...`? `#[]`? — undecided token).
7. Operator overloading: allowed via traits, or forbidden? (Proposal:
   forbidden for arithmetic on built-ins; trait-defined otherwise.)
8. Generic parameter declaration syntax (`fn f<T>(...)` proposal).
