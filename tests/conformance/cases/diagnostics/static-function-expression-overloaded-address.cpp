/* cf-test
purpose = "Reject an addressed overload set without a target signature."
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
  int run() { return g(&this->f); } // cf-fail
};
int main() { return A{}.run(); }
