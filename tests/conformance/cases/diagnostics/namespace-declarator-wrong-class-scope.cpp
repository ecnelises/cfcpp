/* cf-test
purpose = "Reject a member definition outside an enclosing namespace."
clauses = ["dcl.meaning"]
mode = "diagnose"
code = "E.member.definition"
*/
namespace A {
struct C {
  int f();
};
} // namespace A
namespace B {
int A::C::f() { return 42; } // cf-fail
} // namespace B
int main() { return 42; }
