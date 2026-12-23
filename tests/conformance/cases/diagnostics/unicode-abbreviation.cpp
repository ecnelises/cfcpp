/* cf-test
purpose = "Reject Unicode aliases classified as abbreviations."
clauses = ["lex.charset","lex.ccon"]
mode = "diagnose"
code = "E.lex.unicode.name"
years = [23,26]
[cxx26]
clauses = ["lex.charset","lex.ccon","lex.universal.char"]
*/
auto c = U'\N{LF}'; // cf-fail
