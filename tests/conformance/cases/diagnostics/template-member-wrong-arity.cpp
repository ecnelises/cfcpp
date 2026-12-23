/* cf-test
purpose = "Require an outer template head matching the class template."
clauses = ["temp.mem.func","temp.param"]
mode = "diagnose"
code = "E.template.member"
*/
template <class T> struct X {
  int f();
};
template <class T, class U> int X<T>::f() { return 1; } // cf-fail
