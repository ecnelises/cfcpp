/* cf-test
purpose = "A deleted member template is selected before its deletion is checked."
clauses = ["over.over", "dcl.fct.def.delete"]
mode = "diagnose"
code = "E.member.address"
*/
struct Box { template<class T> int get(T) = delete; };
int (Box::*p)(int) = &Box::get; // cf-fail
