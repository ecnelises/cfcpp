/* cf-test
purpose = "Reject a numeric escape in a deletion reason"
clauses = ["dcl.fct.def.delete","lex.string.uneval"]
mode = "diagnose"
code = "E.string.unevaluated"
years = [26]
*/
void f() = delete("foo\123"); // cf-fail
