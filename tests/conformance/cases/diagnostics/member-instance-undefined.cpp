/* cf-test
purpose = "An explicit instantiation definition requires the definition of the member template."
clauses = ["temp.explicit"]
mode = "diagnose"
code = "E.template.instantiation"
*/
struct S {
  template<class T> int f(T);
};
template int S::f<int>(int); // cf-fail
