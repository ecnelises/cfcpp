/* cf-test
purpose = "A specialization cannot discard noexcept from a nonthrowing member template."
clauses = ["temp.expl.spec", "except.spec"]
mode = "diagnose"
code = "E.except.spec"
*/
struct S {
  template<class T> int f(T n) noexcept { return n; }
};
template<> int S::f<int>(int) { return 1; } // cf-fail
