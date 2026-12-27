/* cf-test
purpose = "A member template cannot be explicitly specialized after a call that requires its instantiation."
clauses = ["temp.expl.spec", "temp.inst"]
mode = "diagnose"
code = "E.template.specialization"
*/
struct S {
  template<class T> int f(T n) { return n; }
};
int first() { return S{}.f(2); }
template<> int S::f(int) { return 1; } // cf-fail
