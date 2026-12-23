/* cf-test
purpose = "A surrogate in an identifier cannot designate a Unicode scalar."
clauses = ["lex.charset","lex.name"]
mode = "diagnose"
code = "E.lex"
[cxx26]
clauses = ["lex.charset","lex.name","lex.universal.char"]
*/
int \U0000d800; // cf-fail
