/* cf-test
purpose = "Preserve ordinary lookup in a class without bases."
clauses = ["class.conv.ctor", "class.member.lookup"]
mode = "run"
result = 42
*/
struct Callback {
  int n;
  template<class F> Callback(F &&fn) : n(fn(41)) {}
};
int g(Callback c) { return c.n; }
struct B {};
struct A {
  static int f(int n) { return n + 1; }
  int run() { return g(f); }
};
int main() { return A{}.run(); }
