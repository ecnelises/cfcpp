/* cf-test
purpose = "Diagnose a repeated definition before any instantiation."
clauses = ["temp.mem.class"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> struct X {
  struct S;
};
template<class T> struct X<T>::S {
  T n;
};
template<class T> struct X<T>::S { // cf-fail
  T n;
};
int main() { return 42; }
