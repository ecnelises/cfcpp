/* cf-test
purpose = "Require the exception specification at the call."
clauses = ["temp.inst", "except.spec"]
mode = "diagnose"
code = "E.template"
*/
struct T;
template<class U> struct M {
  int f() noexcept(sizeof(U) > 1) { return 42; } // cf-fail
};
struct O {
  M<T> m;
  int get() { return m.f(); }
};
struct T {
  int n = 42;
};
int main() { return O{}.get(); }
