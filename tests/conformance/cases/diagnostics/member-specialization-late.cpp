/* cf-test
purpose = "Reject a member specialization after a direct use instantiated the primary."
clauses = ["temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct A { int f() { return 17; } };
int g() { return A<int>{}.f(); }
template<> int A<int>::f() { return 42; } // cf-fail
int main() { return g(); }
