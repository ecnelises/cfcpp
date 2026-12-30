/* cf-test
purpose = "Deduce the callback after the enclosing class template is instantiated."
clauses = ["class.conv.ctor", "temp.deduct.call"]
mode = "run"
result = 42
*/
struct Callback {
  int n;
  template<class F> Callback(F &&fn) : n(fn(41)) {}
};
int g(Callback c) { return c.n; }
struct B {};
template<class T> struct A : B {
  static int f(T n) { return n + 1; }
  int run() { return g(f); }
};
int main() { return A<int>{}.run(); }
