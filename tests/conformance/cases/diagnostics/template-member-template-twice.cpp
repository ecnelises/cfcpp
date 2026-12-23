/* cf-test
purpose = "Reject multiple definitions of the same member function template."
clauses = ["temp.mem","basic.def.odr"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct X {
  template <class T> int f(T);
};
template <class T> int X::f(T) { return 1; }
template <class U> int X::f(U) { return 2; } // cf-fail
