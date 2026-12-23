/* cf-test
purpose = "A universal character name cannot introduce a control character in an identifier."
clauses = ["lex.charset","lex.name"]
mode = "diagnose"
code = "E.lex.unicode.basic"
[cxx26]
clauses = ["lex.charset","lex.name","lex.universal.char"]
*/
int \u000a; // cf-fail
