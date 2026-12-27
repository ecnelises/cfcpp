/* cf-test
purpose = "The ordinary class enclosing a member template has no specialization head of its own."
clauses = ["temp.expl.spec", "temp.deduct.decl"]
mode = "diagnose"
code = "E.template.specialization"
*/
struct S {
  template<class T> int f(T n) { return n; }
};
template<> template<> int S::f<int>(int n) { return n; } // cf-fail
