/* cf-test
purpose = "A Unicode figment alias does not supply a character name."
clauses = ["lex.charset","lex.ccon"]
mode = "diagnose"
code = "E.lex.unicode.name"
years = [23,26]
[cxx26]
clauses = ["lex.charset","lex.ccon","lex.universal.char"]
*/
auto c = U'\N{PADDING CHARACTER}'; // cf-fail
