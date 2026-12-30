/* cf-test
purpose = "Deduce a callback through a lambda capturing the current object."
clauses = ["class.conv.ctor", "expr.prim.lambda.capture"]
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
  int run() {
    return [this]() { return g(f); }();
  }
};
int main() { return A{}.run(); }
