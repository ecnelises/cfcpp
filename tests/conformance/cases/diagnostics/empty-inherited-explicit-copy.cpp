/* cf-test
purpose = "Reject implicit list conversion through an explicit derived default constructor."
clauses = ["class.default.ctor", "over.match.list"]
mode = "diagnose"
code = "E.init.explicit"
*/
struct B {
  int n = 42;
  B() {}
  B(int) {}
};
struct D : B {
  using B::B;
  explicit D() {}
};
int take(D d) { return d.n; }
int main() { return take({}); } // cf-fail
