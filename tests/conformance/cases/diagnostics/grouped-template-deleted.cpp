/* cf-test
purpose = "Calling the deleted template remains ill-formed."
clauses = ["temp.fct", "dcl.fct.def.delete"]
mode = "diagnose"
code = "E.overload.deleted"
*/
template<class T> void(f)(T) = delete;
int main() { f(42); } // cf-fail
