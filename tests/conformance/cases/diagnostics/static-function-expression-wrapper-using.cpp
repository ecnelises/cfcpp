/* cf-test
purpose = "Reject a static function made private by a using-declaration."
clauses = ["class.conv.ctor", "namespace.udecl"]
mode = "diagnose"
code = "E.member.access"
*/
struct Callback {
  int n;
  template<class F> Callback(F &&fn) : n(fn(41)) {}
};
int g(Callback c) { return c.n; }
struct B {
  static int f(int x) { return x + 1; }
};
struct A : B {
private:
  using B::f;
};
int main() { return g(A{}.f); } // cf-fail
