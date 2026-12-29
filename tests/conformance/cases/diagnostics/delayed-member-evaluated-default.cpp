/* cf-test
purpose = "Check the default argument when the caller uses it."
clauses = ["temp.inst", "dcl.fct.default"]
mode = "diagnose"
code = "E.template"
*/
struct T;
template<class U> struct M {
  int f(int i = sizeof(U)) { return 42; } // cf-fail
};
struct O {
  M<T> m;
  int get() { return m.f(); }
};
struct T {
  int n = 42;
};
int main() { return O{}.get(); }
