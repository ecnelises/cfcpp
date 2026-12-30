/* cf-test
purpose = "Do not pick an ordinary member before deduction when a function template is also present."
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
  template<class T> static T f(T);
  int run() { return g(f); } // cf-fail
};
int main() { return A{}.run(); }
