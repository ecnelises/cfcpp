/* cf-test
purpose = "An explicit specialization of a member template of an implicitly instantiated class also requires a specialization head for the class."
clauses = ["temp.expl.spec", "temp.mem"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct S {
  template<class U> int f(U n) { return n; }
};
template<> int S<int>::f<int>(int n) { return n; } // cf-fail
