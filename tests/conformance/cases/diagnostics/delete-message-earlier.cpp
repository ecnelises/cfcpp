/* cf-test
purpose = "Reject a deletion reason in language editions before C++26"
clauses = ["dcl.fct.def.delete"]
mode = "diagnose"
code = "E.delete.version"
years = [20,23]
*/
int f(int) = delete("too early"); // cf-fail
