/* cf-test
purpose = "Suppressing virtual dispatch still selects the primary definition."
clauses = ["temp.expl.spec", "class.virtual"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct S {
  virtual int f();
};
int g(S<int> &s) { return s.S<int>::f(); }
template<class T> int S<T>::f() { return 1; }
template<> int S<int>::f() { return 42; } // cf-fail
int main() {
  S<int> s;
  return s.f();
}
