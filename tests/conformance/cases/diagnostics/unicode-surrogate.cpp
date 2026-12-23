/* cf-test
purpose = "A universal character cannot designate a high surrogate."
clauses = ["lex.charset","lex.ccon"]
mode = "diagnose"
code = "E.lex"
[cxx26]
clauses = ["lex.charset","lex.ccon","lex.universal.char"]
*/
auto c = U'\uD800'; // cf-fail
