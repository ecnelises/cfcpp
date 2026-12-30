/* cf-test
purpose = "Reject a deleted static callback before its wrapper is built."
clauses = ["class.conv.ctor", "dcl.fct.def.delete"]
mode = "diagnose"
code = "E.overload.deleted"
*/
struct Callback {
  int n;
  template<class F> Callback(F &&fn) : n(fn(41)) {}
};
int g(Callback c) { return c.n; }
struct B {};
struct A : B {
  static int f(int n) = delete;
  int run() { return g(f); } // cf-fail
};
int main() { return A{}.run(); }
