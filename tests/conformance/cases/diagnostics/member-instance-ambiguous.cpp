/* cf-test
purpose = "Incomparable member function templates cannot be explicitly specialized by the same declaration."
clauses = ["temp.deduct.decl", "temp.expl.spec", "temp.func.order"]
mode = "diagnose"
code = "E.template.specialization"
*/
struct S {
  template<class T> int f(T *, int *) { return 1; }
  template<class T> int f(int *, T *) { return 2; }
};
template<> int S::f<>(int *, int *) { return 3; } // cf-fail
