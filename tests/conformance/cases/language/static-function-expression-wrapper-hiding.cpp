/* cf-test
purpose = "Select the derived callback hiding a declaration in the base."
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
  static int f(int);
};
struct A : B {
  static int f(int x) { return x + 1; }
  int run() { return g(f); }
};
int main() { return A{}.run(); }
