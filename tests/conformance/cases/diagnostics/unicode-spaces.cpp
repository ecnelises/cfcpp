/* cf-test
purpose = "Do not collapse repeated spaces in a Unicode name."
clauses = ["lex.charset","lex.ccon"]
mode = "diagnose"
code = "E.lex.unicode.name"
years = [23,26]
[cxx26]
clauses = ["lex.charset","lex.ccon","lex.universal.char"]
*/
auto c = U'\N{LATIN  CAPITAL LETTER A}'; // cf-fail
