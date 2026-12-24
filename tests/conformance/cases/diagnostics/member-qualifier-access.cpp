/* cf-test
purpose = "Check access when a member qualifier is a private alias of the object."
clauses = ["expr.ref", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
  int n;
};
class D : public A {
  using Target = A;
};
int f(D &d) { return d.Target::n; } // cf-fail
