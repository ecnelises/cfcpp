/* cf-test
purpose = "Forbid an encoding prefix in an unevaluated deletion reason"
clauses = ["dcl.fct.def.delete","lex.string.uneval"]
mode = "diagnose"
code = "E.string.unevaluated"
years = [26]
*/
void f() = delete(L"why"); // cf-fail
