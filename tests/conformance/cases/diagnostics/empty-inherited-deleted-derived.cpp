/* cf-test
purpose = "Respect an explicitly deleted derived default constructor."
clauses = ["class.default.ctor", "over.ics.list"]
mode = "diagnose"
code = "E.overload.deleted"
*/
struct B {
  int n = 42;
  B() = default;
  B(int) {}
};
struct D : B {
  using B::B;
  D() = delete;
};
int take(D d) { return d.n; }
int main() { return take({}); } // cf-fail
