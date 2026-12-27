/* cf-test
purpose = "A member template specialization must match the implicit object's cv-qualification."
clauses = ["temp.deduct.decl", "temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
struct S {
  template<class T> int f(T) const { return 0; }
};
template<> int S::f<int>(int) { return 1; } // cf-fail
