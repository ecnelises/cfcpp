/* cf-test
purpose = "Unicode names are case-sensitive."
clauses = ["lex.charset","lex.ccon"]
mode = "diagnose"
code = "E.lex.unicode.name"
years = [23,26]
[cxx26]
clauses = ["lex.charset","lex.ccon","lex.universal.char"]
*/
auto c = U'\N{Snowman}'; // cf-fail
