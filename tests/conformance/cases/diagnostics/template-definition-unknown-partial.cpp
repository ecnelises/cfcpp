/* cf-test
purpose = "Require a declared partial specialization to match a pointer pattern."
clauses = ["temp.mem.func","temp.param"]
mode = "diagnose"
code = "E.template.member"
*/
template <class T> struct X {
  int f();
};
template <class T> int X<T *>::f() { return 42; } // cf-fail
