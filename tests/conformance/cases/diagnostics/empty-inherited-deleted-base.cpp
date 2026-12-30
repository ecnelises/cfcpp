/* cf-test
purpose = "Reject the selected implicit constructor when the base default is deleted."
clauses = ["class.default.ctor", "over.ics.list"]
mode = "diagnose"
code = "E.ctor.deleted"
*/
struct B {
  int n = 42;
  B() = delete;
  B(int a) : n(a) {}
};
struct D : B {
  using B::B;
};
int take(D d) { return d.n; }
int main() { return take({}); } // cf-fail
