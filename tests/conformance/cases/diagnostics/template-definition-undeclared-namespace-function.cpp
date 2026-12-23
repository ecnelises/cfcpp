/* cf-test
purpose = "Require a prior declaration of a qualified namespace member template."
clauses = ["namespace.def"]
mode = "diagnose"
code = "E.member.definition"
*/
namespace X {}
template <class T> int X::f(T arg) { return arg; } // cf-fail
