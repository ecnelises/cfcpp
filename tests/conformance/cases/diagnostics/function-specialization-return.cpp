/* cf-test
purpose = "Reject a specialization with an incompatible result type"
clauses = ["temp.expl.spec", "temp.deduct.decl"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> T f(T);
template<> long f<int>(int) { return 0; } // cf-fail
