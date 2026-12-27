/* cf-test
purpose = "A different return type prevents a match with the declared member template."
clauses = ["temp.deduct.decl", "temp.explicit"]
mode = "diagnose"
code = "E.template.specialization"
*/
struct S {
  template<class T> int f(T) { return 0; }
};
template long S::f<int>(int); // cf-fail
