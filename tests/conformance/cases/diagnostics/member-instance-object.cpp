/* cf-test
purpose = "An explicit instantiation cannot omit this from an explicit object parameter."
clauses = ["temp.explicit", "dcl.fct", "temp.deduct.decl"]
mode = "diagnose"
code = "E.template.specialization"
years = [23, 26]
*/
struct S {
  template<class T> int f(this T &) { return 1; }
};
template int S::f<S>(S &); // cf-fail
