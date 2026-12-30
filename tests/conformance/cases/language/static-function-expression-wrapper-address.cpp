/* cf-test
purpose = "Pass the address of the selected static function to the wrapper."
clauses = ["class.conv.ctor", "expr.unary.op"]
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
  int run() { return g(&f); }
};
int main() { return A{}.run(); }
