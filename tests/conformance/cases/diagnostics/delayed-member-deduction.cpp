/* cf-test
purpose = "Require the body for a deduced return type."
clauses = ["temp.inst", "dcl.spec.auto"]
mode = "diagnose"
code = "E.sema"
*/
struct T;
template<class U> struct M {
  auto f() { return U{}.n; } // cf-fail
};
struct O {
  M<T> m;
  int get() { return m.f(); }
};
struct T {
  int n = 42;
};
int main() { return O{}.get(); }
