/* cf-test
purpose = "A base without declared constructors still permits a default-constructed derived temporary."
clauses = ["class.default.ctor", "over.ics.list"]
mode = "run"
result = 42
*/
struct B {
  int n = 42;
};
struct D : B {
  using B::B;
};
int take(const D &d) { return d.n; }
int main() { return take({}); }
