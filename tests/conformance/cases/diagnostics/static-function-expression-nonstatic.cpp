/* cf-test
purpose = "Reject an unbound non-static member as a callback."
clauses = ["temp.deduct.call", "expr.ref"]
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
  int f(int n) { return n + 1; }
  int run() { return g(f); } // cf-fail
};
int main() { return A{}.run(); }
