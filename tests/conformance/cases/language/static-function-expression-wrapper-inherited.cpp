/* cf-test
purpose = "Use a callback inherited from a base."
clauses = ["class.conv.ctor", "class.member.lookup"]
mode = "run"
result = 42
*/
struct Callback {
  int n;
  template<class F> Callback(F &&fn) : n(fn(41)) {}
};
int g(Callback c) { return c.n; }
struct B {
  static int f(int n) { return n + 1; }
};
struct A : B {
  int run() { return g(f); }
};
int main() { return A{}.run(); }
