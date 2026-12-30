/* cf-test
purpose = "Handle an explicitly qualified static callback through this."
clauses = ["class.conv.ctor", "expr.prim.id.qual"]
mode = "run"
result = 42
*/
struct Callback {
  int n;
  template<class F> Callback(F &&fn) : n(fn(41)) {}
};
int g(Callback c) { return c.n; }
struct B {};
struct A : B {
  static int f(int n) { return n + 1; }
  int run() { return g(this->A::f); }
};
int main() { return A{}.run(); }
