/* cf-test
purpose = "Preserve the derived default constructor when the base has another constructor template."
clauses = ["class.default.ctor", "over.ics.list"]
mode = "run"
result = 42
*/
struct B {
  int n;
  B() : n(42) {}
  template<class T> B(T) : n(0) {}
};
struct D : B {
  using B::B;
};
int take(const D &d) { return d.n; }
int main() { return take({}); }
