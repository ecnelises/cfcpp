/* cf-test
purpose = "Bind an empty list to a reference through the derived default constructor."
clauses = ["class.default.ctor", "over.ics.list"]
mode = "run"
result = 42
*/
struct B {
  int n = 42;
  B() = default;
  B(int x) : n(x) {}
};
struct D : B {
  using B::B;
};
int take(const D &d) { return d.n; }
int main() { return take({}); }
