/* cf-test
purpose = "An escape cannot introduce a basic Latin letter in an identifier."
clauses = ["lex.charset","lex.name"]
mode = "diagnose"
code = "E.lex.unicode.basic"
[cxx26]
clauses = ["lex.charset","lex.name","lex.universal.char"]
*/
int \u0041; // cf-fail
