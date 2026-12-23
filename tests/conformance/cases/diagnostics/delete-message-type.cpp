/* cf-test
purpose = "Diagnose a deleted function designated in an unevaluated operand"
clauses = ["dcl.fct.def.delete","dcl.type.decltype"]
mode = "diagnose"
code = "E.overload.deleted"
years = [26]
*/
int f() = delete("stop");
using T = decltype(f()); // cf-fail
