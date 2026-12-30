/* cf-test
purpose = "Reject a callback inherited from an inaccessible declaration."
clauses = ["class.conv.ctor", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
struct Callback {
  int n;
  template<class F> Callback(F &&fn) : n(fn(41)) {}
};
int g(Callback c) { return c.n; }
struct B {
private:
  static int f(int);
};
struct A : B {
  int run() { return g(f); } // cf-fail
};
int main() { return A{}.run(); }
