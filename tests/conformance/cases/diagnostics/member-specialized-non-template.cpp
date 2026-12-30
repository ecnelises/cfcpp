/* cf-test
purpose = "Reject a template head on the member of an ordinary non-template class."
clauses = ["temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
struct A {
  int f();
};
using X = A;
template<> int X::f() { return 42; } // cf-fail
int main() { return 42; }
