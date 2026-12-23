/* cf-test
purpose = "A fixed short universal character name requires four hexadecimal digits."
clauses = ["lex.charset","lex.name"]
mode = "diagnose"
code = "E.lex"
[cxx26]
clauses = ["lex.charset","lex.name","lex.universal.char"]
*/
int \u123; // cf-fail
