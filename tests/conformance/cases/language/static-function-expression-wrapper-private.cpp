/* cf-test
purpose = "Grant access from the static member's own declaring class."
clauses = ["class.conv.ctor", "class.access"]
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
private:
  static int f(int n) { return n + 1; }

public:
  int run() { return g(f); }
};
int main() { return A{}.run(); }
