/* cf-test
purpose = "Require a literal between the deletion reason parentheses"
clauses = ["dcl.fct.def.delete","lex.string.uneval"]
mode = "diagnose"
code = "E.string.unevaluated"
years = [26]
*/
void f() = delete(); // cf-fail
