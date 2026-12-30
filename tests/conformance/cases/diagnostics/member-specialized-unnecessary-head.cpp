/* cf-test
purpose = "Reject a template head on an ordinary non-template constructor."
clauses = ["class.qual", "temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
struct A {
  A();
};
using B = A;
template<> B::A() {} // cf-fail
int main() { return 42; }
