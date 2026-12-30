/* cf-test
purpose = "Preserve an unresolved set of two static functions for an unconstrained parameter."
clauses = ["temp.deduct.call", "over.over"]
mode = "diagnose"
code = "E.overload.none"
*/
struct Callback {
  int n;
  template<class F> Callback(F &&fn) : n(fn(41)) {}
};
int g(Callback c) { return c.n; }
struct B {};
struct A : B {
  static int f(int n) { return n + 1; }
  static int f(char);
  int run() { return g(f); } // cf-fail
};
int main() { return A{}.run(); }
