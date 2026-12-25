/* cf-test
purpose = "Reject a specialization with incompatible parameter types"
clauses = ["temp.expl.spec", "temp.deduct.decl"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> int f(T);
template<> int f<int>(double) { return 0; } // cf-fail
