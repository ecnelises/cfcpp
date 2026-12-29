/* cf-test
purpose = "Check the immediate invocation while its argument is incomplete."
clauses = ["temp.inst", "expr.const"]
mode = "diagnose"
code = "E.sema"
*/
struct T;
template<class U> struct M {
  static consteval int f() { return U{}.n; } // cf-fail
};
struct O {
  int get() { return M<T>::f(); }
};
struct T {
  int n = 42;
};
int main() { return O{}.get(); }
