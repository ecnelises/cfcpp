/* cf-test
purpose = "A specialization of a member function template cannot introduce a default argument."
clauses = ["temp.expl.spec", "dcl.fct.default"]
mode = "diagnose"
code = "E.template.specialization"
*/
struct S {
  template<class T> int f(T n) { return n; }
};
template<> int S::f<int>(int n = 2) { return n; } // cf-fail
