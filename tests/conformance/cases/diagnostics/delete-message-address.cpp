/* cf-test
purpose = "Reject taking the unique address of a deleted function"
clauses = ["dcl.fct.def.delete"]
mode = "diagnose"
code = "E.overload.deleted"
*/
void f() = delete;
auto x = &f; // cf-fail
