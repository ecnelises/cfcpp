/* cf-test
purpose = "Reject a base with no constructor accepting zero arguments."
clauses = ["class.default.ctor", "class.base.init"]
mode = "diagnose"
code = "E.ctor.deleted"
*/
struct B {
  int n = 42;
  B(int) {}
};
struct D : B {
  using B::B;
};
int main() {
  D d{}; // cf-fail
  return d.n;
}
